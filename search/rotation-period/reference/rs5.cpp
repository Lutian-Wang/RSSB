// All rotation-symmetric n-bit S-boxes (n=6,7,8) whose generator depends on at most 5 inputs, with the
// exact generator latency from lib5: S(x)_i = f(rotr(x,i)).  Prints, per (DU, L, deg) class, the minimum latency.
// usage: rs5 lib.bin n
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <map>
#include <array>
#include <algorithm>
#include <omp.h>
using namespace std;
typedef uint32_t u32;
int NB,M;
inline int rl(int x,int k){ k%=NB; if(!k) return x; return ((x<<k)|(x>>(NB-k)))&(M-1); }
inline int rr(int x,int k){ return rl(x,NB-k%NB); }
int main(int argc,char**argv){
    NB=atoi(argv[2]); M=1<<NB;
    FILE* fi=fopen(argv[1],"rb"); vector<pair<u32,int>> C; { u32 r[2]; while(fread(r,4,2,fi)==2){ u32 f=r[0]; if(__builtin_popcount(f)!=16) continue; if(f&1) f=~f; C.push_back({f,(int)r[1]}); } } fclose(fi);
    sort(C.begin(),C.end()); { size_t j=0; for(size_t i=0;i<C.size();i++){ if(j&&C[j-1].first==C[i].first) continue; C[j++]=C[i]; } C.resize(j); }
    vector<array<int,5>> subs;   // 5-subsets containing input 0, one per rotation class
    { vector<int> seen(M,0); for(int m=0;m<M;m++) if(__builtin_popcount(m)==5 && !seen[m]){ int mm=m; for(int k=0;k<NB;k++){ seen[rl(m,k)]=1; if(rl(m,k)&1) mm=rl(m,k); } array<int,5> v; int k=0; for(int i=0;i<NB;i++) if((mm>>i)&1) v[k++]=i; subs.push_back(v); } }
    vector<int> reps; for(int x=1;x<M;x++){ int m=x; for(int k=1;k<NB;k++) m=min(m,rl(x,k)); if(m==x) reps.push_back(x); }
    fprintf(stderr,"n=%d balanced generators=%zu subset classes=%zu\n",NB,C.size(),subs.size());
    struct Rec{ int t; u32 g; int sub; long cnt; };
    map<array<int,3>,Rec> best; long nbij=0;
    #pragma omp parallel
    { map<array<int,3>,Rec> lb; long lbij=0;
      #pragma omp for schedule(dynamic,4096) nowait
      for(size_t ci=0;ci<C.size();ci++) for(size_t si=0;si<subs.size();si++) for(int pol=0;pol<1;pol++){
        u32 g=C[ci].first; const array<int,5>& v=subs[si];
        uint8_t fb[256]; for(int x=0;x<M;x++){ int xx= pol? x^(M-1):x; int y=0; for(int i=0;i<5;i++) y|=((xx>>v[i])&1)<<i; fb[x]=(g>>y)&1; }
        uint8_t S[256]; bool used[256]={0}; bool ok=true;
        for(int x=0;x<M&&ok;x++){ int y=0; for(int i=0;i<NB;i++) y|=fb[rr(x,i)]<<i; S[x]=y; if(used[y]) ok=false; used[y]=true; }
        if(!ok) continue; lbij++;
        int du=0; for(int d: reps){ int ct[256]={0}; for(int x=0;x<M;x++){ int c=++ct[S[x]^S[x^d]]; if(c>du) du=c; } }
        int lin=0, dmin=99; int16_t a[256];
        for(int u: reps){ for(int x=0;x<M;x++) a[x]=(__builtin_popcount(u&S[x])&1)?-1:1;
            for(int h=1;h<M;h<<=1) for(int i=0;i<M;i+=2*h) for(int j=i;j<i+h;j++){ int16_t p=a[j],q=a[j+h]; a[j]=p+q; a[j+h]=p-q; }
            for(int w=0;w<M;w++) lin=max(lin,abs((int)a[w]));
            uint8_t an[256]; for(int x=0;x<M;x++) an[x]=__builtin_popcount(u&S[x])&1;
            for(int k=0;k<NB;k++) for(int x=0;x<M;x++) if((x>>k)&1) an[x]^=an[x^(1<<k)];
            int d=0; for(int x=0;x<M;x++) if(an[x]) d=max(d,__builtin_popcount(x)); dmin=min(dmin,d); }
        array<int,3> key={du,lin,dmin}; auto it=lb.find(key);
        if(it==lb.end()) lb[key]={C[ci].second,pol?~g:g,(int)si,1}; else { it->second.cnt++; if(C[ci].second<it->second.t){ it->second.t=C[ci].second; it->second.g=pol?~g:g; it->second.sub=si; } }
      }
      #pragma omp critical
      { nbij+=lbij; for(auto& kv: lb){ auto it=best.find(kv.first); if(it==best.end()) best[kv.first]=kv.second; else { it->second.cnt+=kv.second.cnt; if(kv.second.t<it->second.t){ long c=it->second.cnt; it->second=kv.second; it->second.cnt=c; } } } }
    }
    printf("n=%d bijective RSSBs with <=5-input generator: %ld\n",NB,nbij);
    for(auto& kv: best){ printf("n=%d DU=%d L=%d NL=%d deg=%d minLat=%.3f count=%ld gen=%08x%s vars=",NB,kv.first[0],kv.first[1],M/2-kv.first[1]/2,kv.first[2],kv.second.t/1000.0,kv.second.cnt,kv.second.g,""); for(int i=0;i<5;i++) printf("%d",subs[kv.second.sub][i]); printf("\n"); }
}
