// Exhaustive search for 5-bit bijections with DU <= U and linearity <= LAM whose coordinates all have
// latency cost min(t(f),t(~f)) <= T, walking the ladder of latencies upward.  Input: lib5 output.
// At level T every solution not already present at a lower level contains a coordinate of cost exactly T;
// up to input-variable permutation that coordinate is an orbit representative (f0).  The other four
// coordinates range over all candidates of cost <= T (in increasing order).  Every nonzero linear
// combination must be balanced with linearity <= LAM; partial differential bounds prune further.
// usage: sbox5 lib.bin U LAM [Tfrom Tto] [maxhits]
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <omp.h>
using namespace std;
typedef uint32_t u32;
static u32 LINF[32];
static int U, LAM, LO, HI;
static inline bool good(u32 h){            // balanced, all |Walsh| <= LAM  (h(0)=0)
    if(__builtin_popcount(h)!=16) return false;
    for(int a=1;a<32;a++){ int p=__builtin_popcount(h^LINF[a]); if(p<LO||p>HI) return false; }
    return true;
}
static inline u32 swapadj(u32 f,int i){
    static const u32 M[4]={0x22222222u,0x0C0C0C0Cu,0x00F000F0u,0x0000FF00u};
    int sh=1<<i; u32 t=((f>>sh)^f)&M[i]; return f^t^(t<<sh);
}
static int SJT[119];
void initSJT(){ int p[5]={0,1,2,3,4}, dir[5]={-1,-1,-1,-1,-1}; int k=0;
    while(true){ int mi=-1; for(int i=0;i<5;i++){ int j=i+dir[i]; if(j>=0&&j<5&&p[j]<p[i]&&(mi<0||p[i]>p[mi])) mi=i; }
        if(mi<0) break; int j=mi+dir[mi]; SJT[k++]=min(mi,j); int v=p[mi]; swap(p[mi],p[j]); swap(dir[mi],dir[j]);
        for(int i=0;i<5;i++) if(p[i]>v) dir[i]=-dir[i]; } }
static inline u32 canon(u32 f){ u32 m=f; for(int k=0;k<119;k++){ f=swapadj(f,SJT[k]); if(f<m) m=f; } return m; }
// partial differential bound: k coordinates, every (a, b) count <= U * 2^(5-k)
static inline bool duok(const u32* f,int k){
    int lim=U<<(5-k); if(lim>=32) return true;
    uint8_t v[32]; for(int x=0;x<32;x++){ int y=0; for(int i=0;i<k;i++) y|=((f[i]>>x)&1)<<i; v[x]=y; }
    for(int a=1;a<32;a++){ uint8_t c[32]={0}; for(int x=0;x<32;x++){ if(++c[v[x]^v[x^a]]>lim) return false; } }
    return true;
}
static int degf(u32 f){ uint8_t a[32]; for(int x=0;x<32;x++) a[x]=(f>>x)&1;
    for(int k=0;k<5;k++) for(int x=0;x<32;x++) if((x>>k)&1) a[x]^=a[x^(1<<k)];
    int d=0; for(int x=0;x<32;x++) if(a[x]) d=max(d,__builtin_popcount(x)); return d; }
int main(int argc,char**argv){
    if(argc<4){ fprintf(stderr,"usage: sbox5 lib.bin U LAM [Tfrom Tto] [maxhits]\n"); return 1; }
    U=atoi(argv[2]); LAM=atoi(argv[3]); LO=16-LAM/2; HI=16+LAM/2;
    int TF= argc>4? lround(atof(argv[4])*1000):0, TT= argc>5? lround(atof(argv[5])*1000):1<<30; long MAXH= argc>6? atol(argv[6]):1;
    initSJT();
    for(int a=0;a<32;a++){ u32 l=0; for(int x=0;x<32;x++) if(__builtin_popcount(a&x)&1) l|=1u<<x; LINF[a]=l; }
    // load, normalize (f(0)=0), keep balanced with linearity <= LAM, min cost
    FILE* fi=fopen(argv[1],"rb"); if(!fi){ perror("lib"); return 1; }
    vector<pair<u32,int>> C; { u32 rec[2]; while(fread(rec,4,2,fi)==2){ u32 f=rec[0]; if(__builtin_popcount(f)!=16) continue; if(f&1) f=~f; if(!good(f)) continue; C.push_back({f,(int)rec[1]}); } } fclose(fi);
    sort(C.begin(),C.end()); { size_t j=0; for(size_t i=0;i<C.size();i++){ if(j&&C[j-1].first==C[i].first) continue; C[j++]=C[i]; } C.resize(j); }
    sort(C.begin(),C.end(),[](const pair<u32,int>&a,const pair<u32,int>&b){ return a.second<b.second || (a.second==b.second && a.first<b.first); });
    vector<int> levels; for(auto& c: C) if(levels.empty()||levels.back()!=c.second) levels.push_back(c.second);
    printf("class DU<=%d L<=%d: %zu candidate coordinates (balanced, linearity<=%d, f(0)=0) on %zu levels, library up to %.3f ps\n",U,LAM,C.size(),LAM,levels.size(),levels.empty()?0.0:levels.back()/1000.0);
    vector<u32> F(C.size()); for(size_t i=0;i<C.size();i++) F[i]=C[i].first;
    auto t0=chrono::steady_clock::now(); long hits=0;
    for(int T: levels){
        if(T>TT) break;
        size_t nb=0, ne=0; while(nb<C.size()&&C[nb].second<T) nb++; ne=nb; while(ne<C.size()&&C[ne].second==T) ne++;
        if(T<TF) continue;
        vector<u32> reps; for(size_t i=nb;i<ne;i++) if(canon(F[i])==F[i]) reps.push_back(F[i]);
        long long nodes=0, bij=0; long lhits=0; u32 best[5]; int bestdeg=-1; size_t done=0; bool timeout=false;
        if(getenv("SHUFFLE")){ srand(atoi(getenv("SHUFFLE"))); for(size_t i=reps.size();i>1;i--) swap(reps[i-1],reps[rand()%i]); }
        double TL= getenv("TLIMIT")?atof(getenv("TLIMIT")):1e18; auto tl0=chrono::steady_clock::now();
        #pragma omp parallel for schedule(dynamic,1) reduction(+:nodes,bij)
        for(size_t r=0;r<reps.size();r++){
            if(hits+lhits>=MAXH || timeout) continue;
            if(chrono::duration<double>(chrono::steady_clock::now()-tl0).count()>TL){ timeout=true; continue; }
            u32 f[5]; f[0]=reps[r];
            vector<u32> c1; c1.reserve(4096);
            for(size_t i=0;i<ne;i++){ u32 g=F[i]; if(g==f[0]) continue; if(!good(g^f[0])) continue; f[1]=g; if(!duok(f,2)) continue; c1.push_back(g); }
            vector<u32> c2,c3,c4;
            for(size_t i1=0;i1<c1.size();i1++){
                if(hits+lhits>=MAXH) break;
                f[1]=c1[i1]; u32 x01=f[0]^f[1]; c2.clear();
                for(size_t i=i1+1;i<c1.size();i++){ u32 g=c1[i]; if(good(g^f[1])&&good(g^x01)){ f[2]=g; if(duok(f,3)) c2.push_back(g); } }
                nodes+=c1.size()-i1;
                for(size_t i2=0;i2<c2.size();i2++){
                    f[2]=c2[i2]; u32 m[4]={f[2],f[2]^f[0],f[2]^f[1],f[2]^x01}; c3.clear();
                    for(size_t i=i2+1;i<c2.size();i++){ u32 g=c2[i]; if(good(g^m[0])&&good(g^m[1])&&good(g^m[2])&&good(g^m[3])){ f[3]=g; if(duok(f,4)) c3.push_back(g); } }
                    for(size_t i3=0;i3<c3.size();i3++){
                        f[3]=c3[i3]; u32 q[8]; for(int k=0;k<4;k++){ q[k]=m[k]^f[3]; } q[4]=f[3]; q[5]=f[3]^f[0]; q[6]=f[3]^f[1]; q[7]=f[3]^x01;
                        for(size_t i=i3+1;i<c3.size();i++){ u32 g=c3[i]; bool ok=true; for(int k=0;k<8&&ok;k++) ok=good(g^q[k]); if(!ok) continue;
                            f[4]=g; bij++; if(!duok(f,5)) continue;
                            int dmin=9; for(int b=1;b<32;b++){ u32 h=0; for(int k=0;k<5;k++) if((b>>k)&1) h^=f[k]; dmin=min(dmin,degf(h)); }
                            #pragma omp critical
                            { lhits++; if(dmin>bestdeg){ bestdeg=dmin; memcpy(best,f,sizeof(best)); } }
                        }
                    }
                }
            }
            #pragma omp atomic
            done++;
        }
        double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
        printf("T=%8.3f cand<=T=%9zu new=%8zu reps=%6zu nodes=%lld bijections(L ok)=%lld hits=%ld %s [%.1fs]\n",T/1000.0,ne,ne-nb,reps.size(),nodes,bij,lhits,(done==reps.size()&&!timeout)?"EXHAUSTIVE":"partial",el); fflush(stdout);
        if(lhits){ hits+=lhits;
            // actual DU / linearity / degree of the best hit
            int S[32]; for(int x=0;x<32;x++){ S[x]=0; for(int k=0;k<5;k++) S[x]|=((best[k]>>x)&1)<<k; }
            int du=0; for(int a=1;a<32;a++){ int c[32]={0}; for(int x=0;x<32;x++) du=max(du,++c[S[x]^S[x^a]]); }
            int lin=0; for(int b=1;b<32;b++){ u32 h=0; for(int k=0;k<5;k++) if((b>>k)&1) h^=best[k]; for(int a=0;a<32;a++) lin=max(lin,abs(32-2*__builtin_popcount(h^LINF[a]))); }
            printf("HIT class DU<=%d L<=%d minimum latency %.3f ps: DU=%d L=%d deg=%d  S =",U,LAM,T/1000.0,du,lin,bestdeg); for(int x=0;x<32;x++) printf(" %d",S[x]);
            printf("\n  coordinates (truth tables, f(0)=0 form):"); for(int k=0;k<5;k++) printf(" %08x",best[k]); printf("\n"); fflush(stdout);
            if(hits>=MAXH) break; }
    }
    if(!hits) printf("NO S-box of class DU<=%d L<=%d with latency <= %.3f ps (exhaustive)\n",U,LAM,min(TT,levels.empty()?0:levels.back())/1000.0);
}
