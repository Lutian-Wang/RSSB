#define main earlier_search_main
#include "small5.cpp"
#undef main
#include <immintrin.h>
#include <random>
using U64=uint64_t;
W squeeze(W w,W mask){
#ifdef __BMI2__
    return _pext_u32(w,mask);
#else
    W r=0;int j=0;for(;mask;mask&=mask-1,++j)if(w&(mask&-mask))r|=1u<<j;return r;
#endif
}
constexpr W cut[6]={0xffffu,0xffff0000u,0xff00ffu,0x00ffff00u,0x55555555u,0xaaaaaaaau};
struct Bank{vector<int> offsets;vector<W> list;void load(const vector<Function>& f,W mask){
    offsets.assign(65537,0);for(auto c:f)++offsets[1+squeeze(c.w,mask)];
    partial_sum(offsets.begin(),offsets.end(),offsets.begin());auto next=offsets;list.resize(f.size());
    for(auto c:f)list[next[squeeze(c.w,mask)]++]=c.w;
}};
array<Bank,6> banks;
struct Quota{W inputs;int count;};
struct Query{
    W yes=0,no=0;Quota rows[16];int nr=0,bank=0;W freeaddr=0,base=0;
    pair<W,W> pairs[6];int pairs_used=0;
    void init(const W cells[16],int bit){
        for(int i=0;i<16;++i){W x=cells[i];if(!x)continue;int n=popcount(x),k=popcount(cells[(i%4)*4+i/4]&parity[1<<bit]);
            if(!k)no|=x;else if(k==n)yes|=x;else rows[nr++]={x,k};}
        for(int a=0;a<4;++a)for(int b=a+1;b<4;++b){
            W u=cells[4*a+b]&parity[1<<bit],v=cells[4*b+a]&parity[1<<bit];
            if(u||v)pairs[pairs_used++]={u,v};}
        auto known=yes|no;int best=-1;
        for(int i=0;i<6;++i){int v=popcount(known&cut[i]);if(v>best){bank=i;best=v;}}
        freeaddr=(~squeeze(known,cut[bank]))&65535;base=squeeze(yes,cut[bank]);
    }
    void list(vector<W>& v)const{
        const auto& idx=banks[bank];W known=yes|no;v.clear();
        for(W s=freeaddr;;s=(s-1)&freeaddr){int addr=base|s;
            for(int i=idx.offsets[addr];i<idx.offsets[addr+1];++i){auto w=idx.list[i];if((w&known)!=yes)continue;
                bool ok=true;for(int k=0;k<nr;++k)if(popcount(w&rows[k].inputs)!=rows[k].count){ok=false;break;}
                for(int k=0;k<pairs_used&&ok;++k)ok=popcount(w&pairs[k].first)==popcount(w&pairs[k].second);
                if(ok)v.push_back(w);}
            if(!s)break;
        }
    }
};
// Four fixed output bits leave two possible partners for each x. For each
// reciprocal pair of doubleton cells the choice is a single binary switch.
template<class Visit> void last_coordinate(W f,W g,W u,W v,int other1,int other2,int last,Visit& use){
    W h=u^v;if(popcount(h)!=16 || popcount(h^f)!=16 || popcount(h^g)!=16 || popcount(h^g^f)!=16)return;
    if(popcount(u^parity[1<<other2])!=popcount(v^parity[1<<other1]))return;
    int base[32],delta=1<<last;
    for(int x=0;x<32;++x)base[x]=((f>>x)&1)|(((g>>x)&1)<<1)|(((u>>x)&1)<<other1)|(((v>>x)&1)<<other2);
    W word=0,switches[16];int ns=0;
    for(int x=0;x<32;++x){
        int a=x&~delta,b=base[x];
        bool k0=base[b]==a,k1=base[b|delta]==a;
        if(!k0&&!k1)return;
        if(k0&&k1){
            if(base[x^delta]!=b)return;
            if(x&delta)word|=1u<<x;
            if(x==a&&a<=b)switches[ns++]=(1u<<a)|(1u<<(a|delta))|(1u<<b)|(1u<<(b|delta));
        }else if(k1)word|=1u<<x;
    }
    for(unsigned i=0;i<(1u<<ns);++i){if(i)word^=switches[countr_zero(i)];if(use(word,base,delta))return;}
}
// Necessary DDT bound using input pairs whose unordered output pair is already determined.
bool ddt_possible(const W cells[16],int U){
    array<unsigned short,1024> counts{};int sx[16],sy[16],ns=0;
    for(int a=0;a<16;++a){W c=cells[a],target=cells[(a%4)*4+a/4];
        int n=popcount(c);if(n==1){sx[ns]=countr_zero(c);sy[ns++]=countr_zero(target);}
        if(n==2){int i=countr_zero(c)^countr_zero(c&(c-1)),j=countr_zero(target)^countr_zero(target&(target-1));
            if(++counts[32*i+j]>U/2)return false;}}
    for(int i=0;i<ns;++i)for(int j=0;j<i;++j)if(++counts[(sx[i]^sx[j])*32+(sy[i]^sy[j])]>U/2)return false;
    return true;
}
struct HalfWord{unsigned short word;unsigned char crossed;};
struct PartnerIndex{
    vector<unsigned short> of_weight[17][17];
    vector<HalfWord> halves[2];
    unsigned char accepted[65536];
    PartnerIndex(){
        for(int n=0;n<=16;++n)for(int i=0;i<(1<<n);++i)of_weight[n][popcount(unsigned(i))].push_back(i);
    }
    static W scatter(W value,W mask){
#ifdef __BMI2__
        return _pdep_u32(value,mask);
#else
        W result=0;for(;mask;mask&=mask-1,value>>=1)if(value&1)result|=mask&-mask;return result;
#endif
    }
    void half(int side,W own,W cross,int need_own,int need_cross){
        auto& h=halves[side];h.clear();
        auto pin=squeeze(parity[2],cut[4+side]);
        for(auto a:of_weight[popcount(cross)][need_cross]){
            W c=scatter(a,cross);auto k=static_cast<unsigned char>(popcount(c&pin));
            for(auto v:of_weight[popcount(own)][need_own])
                h.push_back({static_cast<unsigned short>(c|scatter(v,own)),k});
        }
    }
    // X_ab contains inputs with x0=a and f(x)=b. An involution maps X_ab
    // onto X_ba. Both its x1 marginals and the number with x1=y1=1 agree.
    void get(W f,vector<W>& result){
        W e=cut[4],o=cut[5],q=parity[2];
        W a=e&~f,b=e&f,c=o&~f,d=o&f;
        half(0,squeeze(a,e),squeeze(b,e),popcount(a&q),popcount(c&q));
        half(1,squeeze(d,o),squeeze(c,o),popcount(d&q),popcount(b&q));
        size_t volume[2]{};
        for(int j=0;j<2;++j)for(auto h:halves[j]){
            auto& idx=banks[4+j];volume[j]+=idx.offsets[h.word+1]-idx.offsets[h.word];
        }
        int side=volume[0]>volume[1],other=1-side;
        fill(begin(accepted),end(accepted),255);
        for(auto h:halves[other])accepted[h.word]=h.crossed;
        auto& idx=banks[4+side];result.clear();
        for(auto h:halves[side])for(int j=idx.offsets[h.word];j<idx.offsets[h.word+1];++j){
            W g=idx.list[j];
            if(accepted[squeeze(g,cut[4+other])]==h.crossed)result.push_back(g);
        }
    }
    // A simultaneous permutation of the other four input and output wires
    // lets us choose which remaining coordinate to project second.
    W choose_axis(W f){
        W best=f;size_t score=SIZE_MAX;
        for(int j=1;j<5;++j){
            int delta=(1<<j)-2; W mask=parity[2]&~parity[1<<j];
            W tmp=((f>>delta)^f)&mask, g=f^tmp^(tmp<<delta);
            W e=cut[4],o=cut[5],q=parity[2];
            W a=e&~g,b=e&g,c=o&~g,d=o&g;
            auto combinations=[&](W x,W y){return of_weight[popcount(x)][popcount(y&q)].size();};
            auto left=combinations(a,a)*combinations(b,c),right=combinations(d,d)*combinations(c,b);
            auto estimate=3*min(left,right)+max(left,right);
            if(estimate<score){score=estimate;best=g;}
        }return best;
    }
};
int main(int argc,char**argv){
    if(argc!=9)return 1;init();Lib lib;lib.load(argv[1]);int bound=atoi(argv[2]),U=atoi(argv[3]),L=atoi(argv[4]),shard=atoi(argv[5]),parts=atoi(argv[6]);
    FILE* progress=fopen(argv[8],"w");hits=fopen(argv[7],"w");vector<Function> funcs,anchors;
    bool all_times=getenv("RSSB_VERIFY_ALL_TIMES")!=nullptr;
    for(auto&e:lib.v)for(int p=0;p<2;++p)if(e.t[p]<=bound){W w=p?~e.word:e.word;int l=walsh(w);if(l>L)continue;
        funcs.push_back({w,e.t[p],l});times[w]=e.t[p];if((all_times||e.t[p]==bound)&&canonical(w))anchors.push_back({w,e.t[p],l});}
    vector<Entry>().swap(lib.v);for(int i=0;i<6;++i)banks[i].load(funcs,cut[i]);
    std::mt19937_64 rand(54021);shuffle(anchors.begin(),anchors.end(),rand);
    vector<W> by_w[33][33];for(auto g:funcs)by_w[popcount(g.w^parity[1])][popcount(g.w^parity[3])].push_back(g.w);
    int done=0,total=0;for(int k=shard;k<int(anchors.size());k+=parts)++total;
    fprintf(progress,"anchors=%zu shard=%d/%d assigned=%d functions=%zu bound=%d U=%d L=%d all_times=%d\n",anchors.size(),shard,parts,total,funcs.size(),bound,U,L,int(all_times));fflush(progress);
    vector<W> cs[3],partners;PartnerIndex partner;unsigned long long prefix=0,complete=0;bool hit=false;
    for(int k=shard;k<int(anchors.size())&&!hit;k+=parts){
        W f=anchors[k].w;
#ifdef ORIGINAL_PAIRS
        int a=popcount(f^parity[2]),target=popcount(f^parity[3]);W p1=parity[1]^f,p2=parity[2]^f;
        for(int b=0;b<=32&&!hit;++b)for(auto g:by_w[a][b]){
            if(popcount(g^p1)!=target||popcount(g^p2)!=b||popcount(f^g)!=16)continue;
#else
        f=partner.choose_axis(f);partner.get(f,partners);
        for(auto g:partners){
#endif
            W fib[4]={~f&~g,f&~g,~f&g,f&g};W cells[16];
            for(int i=0;i<16;++i)cells[i]=blocks[i/4]&fib[i%4];
            if(!ddt_possible(cells,U)||walsh(f^g)>L)continue;++prefix;
            Query qs[3];for(int i=0;i<3;++i)qs[i].init(cells,2+i);
            array<int,3> order{0,1,2};sort(order.begin(),order.end(),[&](int x,int y){return popcount(qs[x].yes|qs[x].no)>popcount(qs[y].yes|qs[y].no);});
            bool possible=true;for(int i:order){qs[i].list(cs[i]);if(cs[i].empty()){possible=false;break;}}
            if(!possible)continue;
            sort(order.begin(),order.end(),[&](int a,int b){return cs[a].size()<cs[b].size();});
            auto last=[&](W w,const int* base,int delta){
                ++complete;if(!times.count(w))return false;B t[32];for(int x=0;x<32;++x)t[x]=base[x]|(((w>>x)&1)*delta);
                auto m=check_n(t,5);if(!m.inv)abort();
                if(m.du>U||m.lin>L)return false;
                fprintf(hits,"HIT 5 %d %d %d %d %d %d %d",U,L,bound,m.du,m.lin,m.deg,m.fp);
                for(int x:t)fprintf(hits," %d",x);fputs("\n",hits);fflush(hits);hit=true;return true;
            };
            for(auto c:cs[order[0]]){for(auto d:cs[order[1]]){
                last_coordinate(f,g,c,d,2+order[0],2+order[1],2+order[2],last);if(hit)break;
            }if(hit)break;}
            if(hit)break;
        }
        ++done;if(done%16==0||hit||done==total){fprintf(progress,"done=%d/%d prefixes=%llu completions=%llu hit=%d\n",done,total,prefix,complete,int(hit));fflush(progress);}
    }
    fprintf(progress,"END hit=%d completed_anchors=%d assigned=%d\n",int(hit),done,total);return 0;
}
