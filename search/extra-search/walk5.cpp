#include "shortlib.hpp"
#include <random>
#include <unordered_set>
#include <unordered_map>
#include <sstream>
#include <fstream>
using Tab=array<B,32>;
W linchars[32];mt19937_64 gen;
int choose5(int a){return int(uint32_t(gen())*uint64_t(a)>>32);}
struct Distance{
    unordered_set<W> allowed;unordered_map<W,int> cache;array<vector<W>,256> buckets[4];
    int get(W w){
        if(allowed.count(w))return 0;if(auto p=cache.find(w);p!=cache.end())return p->second;
        int best=16;
        for(W i=w;i&&best>2;i&=i-1)for(W j=~w;j;j&=j-1)if(allowed.count(w^(i&-i)^(j&-j))){best=2;break;}
        if(best>2){for(int k=0;k<4;++k){auto& v=buckets[k][w>>(8*k)&255];if(v.empty())continue;
            unsigned step=max(1u,unsigned(v.size()/96));
            for(unsigned i=(uint32_t(w)^uint32_t(w>>19))%step;i<v.size()&&best>4;i+=step)best=min(best,popcount(w^v[i]));}}
        if(cache.size()>1000000)cache.clear();cache[w]=best;return best;
    }
};
struct SS{int du,l,dist;double e;};
SS evaluate(const Tab&s,Distance& d,int u,int l){
    W w[32]{};int err=0,peak=0,linear=0,dsum=0,lsum=0;
    for(int j=0;j<5;++j){for(int x=0;x<32;++x)w[1<<j]|=W(s[x]>>j&1)<<x;err+=d.get(w[1<<j]);}
    for(int m=1;m<32;++m){if(m&(m-1))w[m]=w[m&(m-1)]^w[m&-m];
        for(int a=1;a<32;++a){int v=abs(32-2*popcount(w[m]^linchars[a]));linear=max(linear,v);if(v>l)lsum+=(v-l)*(v-l);}}
    for(int a=1;a<32;++a){int row[32]{};for(int x=0;x<32;++x)if(x<(x^a))++row[s[x]^s[x^a]];
        for(int y:row){int v=2*y;peak=max(peak,v);if(v>u)dsum+=(v-u)*(v-u);}}
    return{peak,linear,err,err*3.+max(0,peak-u)*2.0+.08*dsum+max(0,linear-l)*1.2+.035*lsum};
}
void shuffle_pairs(Tab& s){
    int a=choose5(32),b=choose5(32);if(a==b)return;
    vector<int> xs{a,b,s[a],s[b]};sort(xs.begin(),xs.end());xs.erase(unique(xs.begin(),xs.end()),xs.end());
    shuffle(xs.begin(),xs.end(),gen);
    while(!xs.empty()){a=xs.back();xs.pop_back();if(xs.empty()||choose5(5)==0)s[a]=a;
        else{b=xs.back();xs.pop_back();s[a]=b;s[b]=a;}}
}
int main(int argc,char**argv){
    if(argc!=8)return 1;Lib lib;lib.load(argv[1]);int T=atoi(argv[2]),U=atoi(argv[3]),L=atoi(argv[4]);gen.seed(T*32+L+21);
    for(int i=0;i<32;++i)for(int x=0;x<32;++x)if(popcount(unsigned(x&i))&1)linchars[i]|=W(1)<<x;
    Distance distance;for(auto& e:lib.v)for(int p=0;p<2;++p)if(e.t[p]<=T){
        W w=p?~e.word:e.word;bool ok=true;for(auto l:linchars)if(abs(32-2*popcount(w^l))>L){ok=false;break;}
        if(ok){distance.allowed.insert(w);for(int k=0;k<4;++k)distance.buckets[k][w>>(8*k)&255].push_back(w);}}
    vector<Tab> seeds;ifstream in(argv[5]);string line;
    while(getline(in,line)){istringstream st(line);vector<long long> a;long long b;while(st>>b)a.push_back(b);
        if(a.size()>=32 && (a[2]==4 || a[2]==6 || a[2]==8)){Tab s;for(int i=0;i<32;++i)s[i]=a[a.size()-32+i];seeds.push_back(s);}}
    if(seeds.empty())return 2;
    vector<Tab> elite;double record=1e10;FILE* out=fopen(argv[7],"w");int budget=atoi(argv[6]);
    for(int restart=0;restart<budget;++restart){Tab s=!elite.empty()&&choose5(4)?elite[choose5(elite.size())]:seeds[choose5(seeds.size())];
        auto c=evaluate(s,distance,U,L);
        for(int k=0;k<2000;++k){auto q=s;shuffle_pairs(q);if(q==s)continue;auto v=evaluate(q,distance,U,L);
            if(v.e<record+.001){
                if(v.e<record){record=v.e;elite.clear();}
                if(elite.size()<48)elite.push_back(q);else elite[choose5(48)]=q;
            }
            if(v.du<=U && v.l<=L && v.dist==0){
                auto props=check_n(q.data(),5);int fs=0;
                for(int j=0;j<5;++j){W w=0;for(int x=0;x<32;++x)w|=W(q[x]>>j&1)<<x;fs=max(fs,lib.time(w));}
                fprintf(out,"HIT 5 %d %d %d %d %d %d %d",U,L,fs,props.du,props.lin,props.deg,props.fp);for(int x:q)fprintf(out," %d",x);fprintf(out,"\n");fclose(out);
                printf("HIT restart=%d step=%d fs=%d\n",restart,k,fs);return 0;
            }
            double temp=.65+6.*(1.-double(k)/2000);
            if(v.e<c.e||generate_canonical<double,40>(gen)<exp((c.e-v.e)/temp)){s=q;c=v;}
        }
    }printf("COMPLETE %d restarts, best joint energy %.3f\n",budget,record);fclose(out);
}
