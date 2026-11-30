// n-bit bijections (n = 6,7,8) whose coordinates each depend on at most 5 of the n inputs, with exact
// coordinate latencies from the 5-variable library (lib5).  Finds, level by level on the latency ladder,
// S-boxes with DU <= U and linearity <= LAM; a level that completes without TLIMIT is exhaustive for
// this family.  f0 (a coordinate of cost exactly T) is a 5-variable orbit representative on inputs 0..4,
// which is complete up to input permutation; the other coordinates are taken in increasing order.
// usage: sboxN lib.bin n U LAM [Tfrom Tto] [maxhits]     env: TLIMIT (s per level), SHUFFLE=seed
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <omp.h>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
struct TT { u64 w[4]; };
static int NB, M, NW, U, LAM;
static inline TT txor(const TT& a,const TT& b){ TT r; for(int i=0;i<4;i++) r.w[i]=a.w[i]^b.w[i]; return r; }
static inline int tpop(const TT& a){ int c=0; for(int i=0;i<NW;i++) c+=__builtin_popcountll(a.w[i]); return c; }
static inline int tget(const TT& a,int x){ return (a.w[x>>6]>>(x&63))&1; }
static inline bool tless(const TT& a,const TT& b){ for(int i=3;i>=0;i--){ if(a.w[i]!=b.w[i]) return a.w[i]<b.w[i]; } return false; }
static inline bool teq(const TT& a,const TT& b){ return a.w[0]==b.w[0]&&a.w[1]==b.w[1]&&a.w[2]==b.w[2]&&a.w[3]==b.w[3]; }
static inline bool good(const TT& h){
    if(tpop(h)!=M/2) return false;
    int16_t a[256]; for(int x=0;x<M;x++) a[x]=1-2*tget(h,x);
    for(int s=1;s<M;s<<=1) for(int i=0;i<M;i+=2*s) for(int j=i;j<i+s;j++){ int16_t p=a[j],q=a[j+s]; a[j]=p+q; a[j+s]=p-q; }
    for(int x=0;x<M;x++) if(a[x]>LAM||a[x]<-LAM) return false;
    return true;
}
static inline bool duok(const TT* f,int k){
    long lim=(long)U<<(NB-k); if(lim>=M) return true;
    uint8_t v[256]; for(int x=0;x<M;x++){ int y=0; for(int i=0;i<k;i++) y|=tget(f[i],x)<<i; v[x]=y; }
    for(int a=1;a<M;a++){ uint16_t c[256]; memset(c,0,sizeof(uint16_t)<<k); for(int x=0;x<M;x++){ if(++c[v[x]^v[x^a]]>lim) return false; } }
    return true;
}
static inline u32 swapadj(u32 f,int i){ static const u32 Mk[4]={0x22222222u,0x0C0C0C0Cu,0x00F000F0u,0x0000FF00u}; int sh=1<<i; u32 t=((f>>sh)^f)&Mk[i]; return f^t^(t<<sh); }
static int SJT[119];
void initSJT(){ int p[5]={0,1,2,3,4}, dir[5]={-1,-1,-1,-1,-1}; int k=0;
    while(true){ int mi=-1; for(int i=0;i<5;i++){ int j=i+dir[i]; if(j>=0&&j<5&&p[j]<p[i]&&(mi<0||p[i]>p[mi])) mi=i; }
        if(mi<0) break; int j=mi+dir[mi]; SJT[k++]=min(mi,j); int v=p[mi]; swap(p[mi],p[j]); swap(dir[mi],dir[j]); for(int i=0;i<5;i++) if(p[i]>v) dir[i]=-dir[i]; } }
static inline u32 canon(u32 f){ u32 m=f; for(int k=0;k<119;k++){ f=swapadj(f,SJT[k]); if(f<m) m=f; } return m; }
static u32 LINF[32];
static inline bool good5(u32 h,int lam5){ if(__builtin_popcount(h)!=16) return false; for(int a=1;a<32;a++){ int p=__builtin_popcount(h^LINF[a]); if(abs(32-2*p)>lam5) return false; } return true; }
struct Cand { TT f; int t; u32 g; uint8_t sub; };
static vector<array<int,5>> SUBS;
static TT place(u32 g,const array<int,5>& v){ TT r; memset(&r,0,sizeof(r)); for(int x=0;x<M;x++){ int y=0; for(int i=0;i<5;i++) y|=((x>>v[i])&1)<<i; if((g>>y)&1) r.w[x>>6]|=1ull<<(x&63); } return r; }
static vector<Cand> C; static long MAXH=1; static long hits=0, lhits=0; static long long bijs=0; static Cand best[8]; static int bestdu=999,bestlin=999;
static volatile bool timeout_=false; static double TL=1e18; static chrono::steady_clock::time_point tl0;
static void finish(const Cand** ch){
    TT f[8]; for(int i=0;i<NB;i++) f[i]=ch[i]->f;
    #pragma omp atomic
    bijs++;
    if(!duok(f,NB)) return;
    int S[256]; for(int x=0;x<M;x++){ S[x]=0; for(int k=0;k<NB;k++) S[x]|=tget(f[k],x)<<k; }
    int du=0; for(int a=1;a<M;a++){ int c[256]={0}; for(int x=0;x<M;x++) du=max(du,++c[S[x]^S[x^a]]); }
    #pragma omp critical
    { lhits++; if(du<bestdu){ bestdu=du; for(int i=0;i<NB;i++) best[i]=*ch[i]; } }
}
// depth k: chosen ch[0..k-1], span = all XOR combinations (2^k entries incl. 0), cand = admissible extensions (indices increasing)
static void rec(int k,const Cand** ch,vector<TT>& span,const vector<const Cand*>& cand){
    if(hits+lhits>=MAXH || timeout_) return;
    if(k==NB){ finish(ch); return; }
    if((int)cand.size()<NB-k) return;
    for(size_t i=0;i<cand.size();i++){
        if(hits+lhits>=MAXH || timeout_) return;
        if(k<=2 && chrono::duration<double>(chrono::steady_clock::now()-tl0).count()>TL){ timeout_=true; return; }
        const Cand* c=cand[i]; ch[k]=c;
        TT f[8]; for(int j=0;j<=k;j++) f[j]=ch[j]->f;
        if(!duok(f,k+1)) continue;
        size_t ns=span.size(); for(size_t s=0;s<ns;s++) span.push_back(txor(span[s],c->f));
        if(k+1==NB){ finish(ch); span.resize(ns); continue; }
        vector<const Cand*> nc; nc.reserve(cand.size()-i);
        for(size_t j=i+1;j<cand.size();j++){ const TT& g=cand[j]->f; bool ok=true; for(size_t s=ns;s<2*ns&&ok;s++) ok=good(txor(g,span[s])); if(ok) nc.push_back(cand[j]); }
        rec(k+1,ch,span,nc);
        span.resize(ns);
    }
}
int main(int argc,char**argv){
    if(argc<5){ fprintf(stderr,"usage: sboxN lib.bin n U LAM [Tfrom Tto] [maxhits]\n"); return 1; }
    NB=atoi(argv[2]); M=1<<NB; NW=(M+63)/64; U=atoi(argv[3]); LAM=atoi(argv[4]);
    int TF= argc>5? lround(atof(argv[5])*1000):0, TTo= argc>6? lround(atof(argv[6])*1000):1<<30; if(argc>7) MAXH=atol(argv[7]);
    if(getenv("TLIMIT")) TL=atof(getenv("TLIMIT"));
    initSJT(); for(int a=0;a<32;a++){ u32 l=0; for(int x=0;x<32;x++) if(__builtin_popcount(a&x)&1) l|=1u<<x; LINF[a]=l; }
    for(int m=0;m<M;m++) if(__builtin_popcount(m)==5){ array<int,5> v; int k=0; for(int i=0;i<NB;i++) if((m>>i)&1) v[k++]=i; SUBS.push_back(v); }
    int lam5=LAM>>(NB-5);
    FILE* fi=fopen(argv[1],"rb"); if(!fi){ perror("lib"); return 1; }
    vector<pair<u32,int>> C5; { u32 r[2]; while(fread(r,4,2,fi)==2){ u32 f=r[0]; if((int)r[1]>TTo) continue; if(__builtin_popcount(f)!=16) continue; if(f&1) f=~f; if(!good5(f,lam5)) continue; C5.push_back({f,(int)r[1]}); } } fclose(fi);
    sort(C5.begin(),C5.end()); { size_t j=0; for(size_t i=0;i<C5.size();i++){ if(j&&C5[j-1].first==C5[i].first) continue; C5[j++]=C5[i]; } C5.resize(j); }
    for(auto& c: C5) for(size_t s=0;s<SUBS.size();s++){ Cand x; x.f=place(c.first,SUBS[s]); x.t=c.second; x.g=c.first; x.sub=s; C.push_back(x); }
    sort(C.begin(),C.end(),[](const Cand&a,const Cand&b){ return tless(a.f,b.f) || (teq(a.f,b.f)&&a.t<b.t); });
    { size_t j=0; for(size_t i=0;i<C.size();i++){ if(j&&teq(C[j-1].f,C[i].f)) continue; C[j++]=C[i]; } C.resize(j); }
    sort(C.begin(),C.end(),[](const Cand&a,const Cand&b){ return a.t<b.t || (a.t==b.t&&tless(a.f,b.f)); });
    vector<int> levels; for(auto& c: C) if(levels.empty()||levels.back()!=c.t) levels.push_back(c.t);
    printf("n=%d class DU<=%d L<=%d: %zu 5-var functions (linearity<=%d), %zu candidate coordinates on %zu levels up to %.3f ps\n",NB,U,LAM,C5.size(),lam5,C.size(),levels.size(),levels.empty()?0.0:levels.back()/1000.0); fflush(stdout);
    auto t0=chrono::steady_clock::now();
    for(int T: levels){
        if(T>TTo) break;
        size_t nb=0; while(nb<C.size()&&C[nb].t<T) nb++; size_t ne=nb; while(ne<C.size()&&C[ne].t==T) ne++;
        if(T<TF) continue;
        // f0: cost exactly T, on inputs 0..4 (subset index 0 = lowest mask), 5-var canonical
        vector<const Cand*> reps; for(size_t i=nb;i<ne;i++){ const Cand& c=C[i]; TT pl=place(canon(c.g),SUBS[0]); if(teq(pl,c.f)) reps.push_back(&c); }
        if(getenv("SHUFFLE")){ srand(atoi(getenv("SHUFFLE"))+T); for(size_t i=reps.size();i>1;i--) swap(reps[i-1],reps[rand()%i]); }
        lhits=0; bijs=0; timeout_=false; tl0=chrono::steady_clock::now(); size_t done=0;
        #pragma omp parallel for schedule(dynamic,1)
        for(size_t r=0;r<reps.size();r++){
            if(hits+lhits>=MAXH || timeout_) continue;
            if(chrono::duration<double>(chrono::steady_clock::now()-tl0).count()>TL){ timeout_=true; continue; }
            const Cand* ch[8]; ch[0]=reps[r]; vector<TT> span; TT z; memset(&z,0,sizeof(z)); span.push_back(z); span.push_back(reps[r]->f);
            vector<const Cand*> c1; TT f2[2]; f2[0]=reps[r]->f;
            for(size_t i=0;i<ne;i++){ if(&C[i]==reps[r]) continue; if(!good(txor(C[i].f,f2[0]))) continue; c1.push_back(&C[i]); }
            rec(1,ch,span,c1);
            if(!timeout_){
                #pragma omp atomic
                done++; }
        }
        double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
        bool exh = done==reps.size() && !timeout_ && hits+lhits<MAXH;
        printf("T=%8.3f cand<=T=%9zu new=%8zu reps=%6zu done=%zu bijections(L ok)=%lld hits=%ld %s [%.1fs]\n",T/1000.0,ne,ne-nb,reps.size(),done,bijs,lhits,exh?"EXHAUSTIVE":(lhits?"hit":"partial"),el); fflush(stdout);
        if(lhits){ hits+=lhits;
            int S[256]; for(int x=0;x<M;x++){ S[x]=0; for(int k=0;k<NB;k++) S[x]|=tget(best[k].f,x)<<k; }
            int16_t a[256]; int lin=0; for(int b=1;b<M;b++){ for(int x=0;x<M;x++) a[x]=(__builtin_popcount(b&S[x])&1)?-1:1;
                for(int s=1;s<M;s<<=1) for(int i=0;i<M;i+=2*s) for(int j=i;j<i+s;j++){ int16_t p=a[j],q=a[j+s]; a[j]=p+q; a[j+s]=p-q; } for(int x=0;x<M;x++) lin=max(lin,abs((int)a[x])); }
            printf("HIT n=%d class DU<=%d L<=%d at %.3f ps: DU=%d L=%d\nS",NB,U,LAM,T/1000.0,bestdu,lin); for(int x=0;x<M;x++) printf(" %d",S[x]); printf("\n");
            for(int k=0;k<NB;k++){ printf("C %d t=%.3f g=%08x vars=",k,best[k].t/1000.0,best[k].g); for(int i=0;i<5;i++) printf("%d",SUBS[best[k].sub][i]); printf("\n"); }
            fflush(stdout); if(hits>=MAXH) break; }
    }
    if(!hits) printf("no hit\n");
}
