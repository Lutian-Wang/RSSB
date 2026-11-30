#include "shortlib.hpp"
#include <random>
#include <fstream>
#include <sstream>
#include <unordered_map>
using T=array<B,64>;
using Ull=uint64_t;
struct Fit{int error,cost,mask;W word;};
struct Slot{int id,r;};
Lib lib;unordered_map<Ull,Fit> memo;
Ull bitvar[6],low[6];
int compact_index[6][32],oid[64],length6[64];
vector<int> groups[7],reps6;
mt19937_64 rng;
int pick(int n){return int((uint32_t(rng())*uint64_t(n))>>32);}
int rot6(int x,int k){return rotate_n(x,k,6);}
Fit project(Ull f){
    if(auto it=memo.find(f);it!=memo.end())return it->second;
    Fit best{999,INF,0,0};
    for(int i=0;i<6;++i){int hd=popcount((f^(f>>(1<<i)))&low[i]);
        if(hd>best.error)continue;W w=0;
        for(int x=0;x<32;++x)w|=((f>>compact_index[i][x])&1)<<x;
        int cost=hd?INF:lib.time(w);
        if(hd<best.error || cost<best.cost)best={hd,cost,63^(1<<i),w};
    }
    if(memo.size()>700000)memo.clear();
    return memo.emplace(f,best).first->second;
}
void init(int r){
    for(int i=0;i<6;++i){for(int x=0;x<64;++x)if(x>>i&1)bitvar[i]|=1ull<<x;low[i]=~bitvar[i];
        for(int x=0;x<32;++x)compact_index[i][x]=(x&((1<<i)-1))|((x>>i)<<(i+1));}
    for(int x=0;x<64;++x){int m=x,len=1;while(rot6(x,r*len)!=x)++len;
        for(int j=1;j<len;++j)m=min(m,rot6(x,r*j));oid[x]=m;length6[x]=len;
        if(m==x){groups[len].push_back(x);if(x)reps6.push_back(x);}}
}
void self_or_pair(T& t,int a,int b,int k,int r){
    for(int j=0;j<length6[a];++j){int x=rot6(a,j*r),y=rot6(b,(j+k)*r);t[x]=y;t[y]=x;}
}
void mutate(T& s,int r){
    int z=pick(100)<90?6/r:1;auto& list=groups[z];int a=list[pick(list.size())],b=list[pick(list.size())];
    if(pick(4)==0){
        int partner=oid[s[a]];int offset=a==partner?(z%2?0:pick(2)*z/2):pick(z);
        self_or_pair(s,a,partner,offset,r);return;
    }
    vector<int> v{a,b,oid[s[a]],oid[s[b]]};sort(v.begin(),v.end());v.erase(unique(v.begin(),v.end()),v.end());
    shuffle(v.begin(),v.end(),rng);
    while(!v.empty()){a=v.back();v.pop_back();
        if(v.empty() || pick(5)==0)self_or_pair(s,a,a,(z%2?0:pick(2)*z/2),r);
        else{b=v.back();v.pop_back();self_or_pair(s,a,b,pick(z),r);}}
}
int realperiod(const T&s){
    for(int k:{1,2,3,6}){bool ok=true;for(int x=0;x<64;++x)if(s[rot6(x,k)]!=rot6(s[x],k)){ok=false;break;}if(ok)return k;}return 6;
}
struct Eval{double energy;int du,physical;array<Fit,3> g;};
Eval eval(const T&s,int r){
    Eval e{};int errors=0;
    for(int j=0;j<r;++j){Ull w=0;for(int x=0;x<64;++x)w|=Ull((s[x]>>j)&1)<<x;
        auto f=project(w);e.g[j]=f;errors+=f.error;
        if(f.error||f.cost>cap)e.physical++; }
    int high=0;
    for(int a:reps6){int count[64]{};for(int x=0;x<64;++x)if(x<(x^a)){
            int v=2*++count[s[x]^s[x^a]];e.du=max(e.du,v);}
        for(int c:count)if(c>4)high+=(c-4)*(c-4);}
    e.energy=e.du+.025*high+2.25*errors+3.25*e.physical;return e;
}
int main(int argc,char**argv){
    if(argc!=7)return 1;int r=atoi(argv[2]),restarts=atoi(argv[3]),steps=atoi(argv[4]);lib.load(argv[1]);
    rng.seed(745310+r);init(r);ifstream orig(argv[5]);string line;vector<T> seeds;
    while(getline(orig,line)){istringstream q(line);int n,p,inv,du,l,d,fp,fs,mask,k;W w;q>>n>>p>>inv>>du>>l>>d>>fp>>fs>>mask>>w>>k;
        if(!inv||du>32)continue;T s;for(auto& x:s){int a;q>>a;x=a;}seeds.push_back(s);}
    if(seeds.empty())return 3;FILE* f=fopen(argv[6],"w");map<tuple<int,int,int>,int> best;int global=64;long long feasible=0;
    vector<T> elite;for(int z=0;z<restarts;++z){
        T state=(elite.empty()||pick(3)==0)?seeds[pick(seeds.size())]:elite[pick(elite.size())];auto c=eval(state,r);
        for(int i=0;i<steps;++i){
            T q=state;mutate(q,r);if(q==state)continue;auto a=eval(q,r);
            if(!a.physical&&a.du<=max(16,global+4)&&realperiod(q)==r){
                ++feasible;auto m=check_n(q.data(),6);if(!m.inv||m.du!=a.du)abort();
                int fs=0;for(int j=0;j<r;++j)fs=max(fs,a.g[j].cost);
                auto k=tuple{m.du,m.lin,m.deg};
                if(!best.count(k)||fs<best[k]){
                    best[k]=fs;fprintf(f,"%d %d %d %d %d %d %d",r,m.du,m.lin,m.deg,m.fp,fs,z);
                    for(int j=0;j<r;++j)fprintf(f," %d %u %d",a.g[j].mask,a.g[j].word,a.g[j].cost);
                    for(int y:q)fprintf(f," %d",y);fprintf(f,"\n");fflush(f);
                    global=min(global,m.du);if(m.du<=global+2){if(elite.size()<96)elite.push_back(q);else elite[pick(elite.size())]=q;}
                }
            }
            double temp=1.4+3.6*(1.-double(i)/steps);
            if(a.energy<=c.energy||generate_canonical<double,40>(rng)<exp((c.energy-a.energy)/temp)){state=q;c=a;}
        }
        if(z%50==49){printf("r %d restart %d/%d best %d feasible_records %lld\n",r,z+1,restarts,global,feasible);fflush(stdout);}
    }
    printf("COMPLETE r=%d restarts=%d proposals_budget=%lld best=%d feasible_records=%lld\n",r,restarts,(long long)restarts*steps,global,feasible);fclose(f);
}
