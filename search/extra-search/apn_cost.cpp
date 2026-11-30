// Exact 5-variable last-cell test. On the 16 set positions of the desired
// balanced output, a NAND/OAI output is the union of the zero sets of its
// two factors. Virtual OR/AND factors keep the original gate latency.
#define main field_generation_main
#include "field_family.cpp"
#undef main
#include <immintrin.h>
#include <memory>
#include <chrono>
enum Flag:unsigned { P2=1,P3=2,A3=4,A4=8,P21=16,O21=32,O22=64,NOR=128 };
constexpr int d2=27886,d3=34767,d4=44487,d21=32651,d22=54596,dnor=40650;
struct Pages{
    vector<W> dir=vector<W>(1<<24);
    vector<unique_ptr<unsigned char[]>> chunks;
    W used=0;
    unsigned char* find(W high)const{auto k=dir[high];return k?chunks[k>>12].get()+((k&4095)<<8):nullptr;}
    unsigned get(W z)const{auto p=find(z>>8);return p?p[z&255]:0;}
    void add(W z,unsigned bits){W& k=dir[z>>8];if(!k){k=++used;
        if((k>>12)>=chunks.size())chunks.emplace_back(new unsigned char[1<<20]{});}
        chunks[k>>12][((k&4095)<<8)|(z&255)]|=bits;}
    void orbit(W z,unsigned bits){if((get(z)&bits)==bits)return;
        add(z,bits);for(int j:adj){z=swapped(z,j);add(z,bits);}}
};
struct Physical{W f;int t;};
vector<Physical> sig;
vector<int> repr;
void physical(Pages& db,int T,const char* path){
    FILE* in=fopen(path,"rb");if(!in)exit(2);
    Physical a;int vmax=T-min({d3,d4,d21,d22,dnor});
    // Only virtual factors need the list of all orientations.
    while(fread(&a,sizeof a,1,in)==1 && a.t<=T-d2){
        W z=~a.f;
        unsigned p=P2;
        if(a.t<=T-d3)p|=P3;
        if(a.t<=T-d21)p|=P21;
        if(popcount(z)<=16)db.add(z,p);
        if(a.t<=vmax){if(canonical5(a.f)==a.f)repr.push_back(sig.size());sig.push_back(a);}
    }fclose(in);
}
void virtuals(Pages& db,int T){
    size_t n=0;int last=-1;
    for(int i:repr){
        auto [a,t]=sig[i];if(last!=t){last=t;while(n<sig.size()&&sig[n].t<=t)++n;}
        unsigned ob=(t<=T-d21?O21:0)|(t<=T-d22?O22:0)|(t<=T-dnor?NOR:0);
        unsigned ab=(t<=T-d3?A3:0)|(t<=T-d4?A4:0);
        if(popcount(a)<16)ab=0;
        auto op=[&](W b){W z=~(a|b);if(popcount(z)<=16)db.orbit(z,ob);};
        auto an=[&](W b){W z=~(a&b);if(popcount(z)<=16)db.orbit(z,ab);};
        if(ob&&ab){for(size_t j=0;j<n;++j){W b=sig[j].f;op(b);an(b);}}
        else if(ob){for(size_t j=0;j<n;++j)op(sig[j].f);}
        else if(ab){for(size_t j=0;j<n;++j)an(sig[j].f);}
    }
}
struct Split{int gate=0;W a=0,b=0;};
struct Query5{
    array<unsigned char,65536> flags,sup,pc;
    array<unsigned char,256> partner;
    vector<unsigned short> large;
    Query5(){for(int i=0;i<65536;++i)pc[i]=popcount(unsigned(i));for(int i=0;i<256;++i){
        partner[i]=(i&P2?P2:0)|(i&P3?A3:0)|(i&A3?P3:0)|(i&A4?A4:0)|
                   (i&P21?O21:0)|(i&O21?P21:0)|(i&O22?O22:0);}}
    bool viable(W z,const Pages& db,Split* result=nullptr){
        if(db.get(z)&NOR){if(result)result->gate=8;return true;}
        // Splitting into low 8 and upper 24 positions uses one page lookup
        // per upper subset. Most zero sets are sparse or share a dense page.
        W lo=z&255,hi=z>>8;int low=1<<popcount(lo);
        unsigned char ls[256];
        for(int i=0;i<low;++i)ls[i]=_pdep_u32(i,lo);
        int high=65536/low;large.clear();
        for(int i=0;i<high;++i){
            auto page=db.find(_pdep_u32(i,hi));
            int off=i*low;
            if(!page){fill_n(flags.begin()+off,low,0);continue;}
            for(int j=0;j<low;++j){int k=off+j;auto f=page[ls[j]]&127;flags[k]=f;
                if(f&&pc[k]>=8)large.push_back(k);}
        }
        if(large.empty())return false;
        if(large.size()<60||result){
            for(int h:large){int p=partner[flags[h]],r=65535^h;
                for(int v=h;;v=(v-1)&h){int k=r|v;if(flags[k]&p){
                    if(result){
                        static constexpr int combos[][3]={{P2,P2,3},{P3,A3,4},{A4,A4,5},{P21,O21,6},{O22,O22,7}};
                        for(auto& item:combos){int a=h,b=k;
                            if(!((flags[a]&item[0])&&(flags[b]&item[1])))swap(a,b);
                            if((flags[a]&item[0])&&(flags[b]&item[1])){
                                *result={item[2],_pdep_u32(a,z),_pdep_u32(b,z)};break;}}
                        if(!result->gate)abort();
                    }return true;}if(!v)break;}}
        }else{
            sup=flags;
            for(int half=1;half<65536;half*=2)for(int a=0;a<65536;a+=2*half)
                for(int b=a;b<a+half;++b)sup[b]|=sup[b+half];
            for(int h:large)if(partner[flags[h]]&sup[65535^h])return true;
        }return false;
    }
};
struct Candidate{array<int,5> ix;W shift,basis;};
#ifndef REUSE_APN
int main(int argc,char**argv){
    if(argc!=8)return 1;init_swaps();int T=atoi(argv[1]);if(T>126886)return 2;
    FILE* log=fopen(argv[7],"w");if(!log)return 2;auto start=chrono::steady_clock::now();
    auto secs=[&]{return chrono::duration<double>(chrono::steady_clock::now()-start).count();};
    auto file=[&](int arg){auto f=fopen(argv[arg],"rb");if(!f)exit(2);return f;};
    FILE* f=file(4);vector<W> words;unordered_map<W,int> index;W w;
    while(fread(&w,4,1,f)==1){index[w]=words.size();words.push_back(w);}fclose(f);
    vector<int> cost(words.size(),INF),freq(words.size());Physical s;
    f=file(3);while(fread(&s,sizeof s,1,f)==1){
        if(popcount(s.f)!=16)continue;
        if(auto i=index.find(s.f);i!=index.end())cost[i->second]=min(cost[i->second],s.t);
        if(auto i=index.find(~s.f);i!=index.end())cost[i->second]=min(cost[i->second],s.t+22048);
    }fclose(f);
    f=file(5);W packed[7];vector<Candidate> candidates;
    while(fread(packed,4,7,f)==7){Candidate c{};
        for(int j=0;j<5;++j){auto k=index.at(packed[j]);c.ix[j]=k;++freq[k];}
        c.shift=packed[5];c.basis=packed[6];candidates.push_back(c);}fclose(f);
    auto missing=[&](const Candidate& c){int n=0;for(auto k:c.ix)if(cost[k]>T)++n;return n;};
    stable_sort(candidates.begin(),candidates.end(),[&](auto& a,auto& b){return missing(a)<missing(b);});
    int hist[6]{};for(auto& c:candidates){++hist[missing(c)];
        sort(c.ix.begin(),c.ix.end(),[&](int i,int j){return freq[i]>freq[j];});}
    fprintf(log,"T=%d conjugates=%zu words=%zu unknown coordinates per conjugate:",T,candidates.size(),words.size());
    for(int x:hist)fprintf(log," %d",x);fprintf(log,"\n");fflush(log);
    Pages db;physical(db,T,argv[2]);fprintf(log,"physical %.1fs virtual_inputs=%zu orbit_mins=%zu pages=%u\n",secs(),sig.size(),repr.size(),db.used);fflush(log);
    virtuals(db,T);vector<Physical>().swap(sig);fprintf(log,"virtuals %.1fs pages=%u\n",secs(),db.used);fflush(log);
    vector<signed char> known(words.size(),-1);for(size_t i=0;i<cost.size();++i)if(cost[i]<=T)known[i]=1;
    Query5 oracle;int tried=0,yes=0,pos=0;bool hit=false;FILE* out=fopen(argv[6],"w");
    for(auto& c:candidates){++pos;bool ok=true;
        for(auto k:c.ix){if(known[k]<0){known[k]=oracle.viable(words[k],db);yes+=known[k];++tried;}
            if(!known[k]){ok=false;break;}}
        if(ok){fprintf(out,"HIT %d shift %u basis",T,c.shift);
            for(int i=0;i<5;++i)fprintf(out," %u",(c.basis>>(5*i))&31);
            fprintf(out," canonical");for(auto i:c.ix)fprintf(out," %08x",words[i]);
            fputs("\n",out);fflush(out);hit=true;break;}
        if(pos%8192==0){fprintf(log,"done %d/%zu queried %d new_yes %d time %.1fs\n",pos,candidates.size(),tried,yes,secs());fflush(log);}
    }
    fprintf(log,"END hit=%d scanned=%d total=%zu queries=%d new_yes=%d seconds=%.1f\n",hit,pos,candidates.size(),tried,yes,secs());
    fclose(log);fclose(out);return 0;
}
#endif
