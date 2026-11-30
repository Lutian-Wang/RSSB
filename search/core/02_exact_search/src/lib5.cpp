// Exact latency library for ALL 5-variable Boolean functions up to a time bound, under M1-M5
// with the cell set {INV,NAND2,NAND3,NAND4,OAI21,OAI22,NOR2} (same as lib_LN, no constants given).
// Dijkstra over the ladder of arrival times.  A 2^32-bit bitmap marks reached functions; every level
// is closed under the 120 input-variable permutations, and one operand of every cell is restricted to
// orbit representatives (the others range over all functions), which is complete up to permutation.
// usage: lib5 Tmax out.bin [threads]     output: records (uint32 truth table, int32 time in 0.001 ps)
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <omp.h>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
static u64* BM;
static inline bool testset(u32 f){ u64 m=1ull<<(f&63); u64 old=__atomic_fetch_or(&BM[f>>6],m,__ATOMIC_RELAXED); return (old&m)==0; }
static inline bool test(u32 f){ return (BM[f>>6]>>(f&63))&1; }
// swap adjacent variables i,i+1 of a 5-var truth table
static inline u32 swapadj(u32 f,int i){
    static const u32 M[4]={0x22222222u,0x0C0C0C0Cu,0x00F000F0u,0x0000FF00u};
    int sh=1<<i; u32 t=((f>>sh)^f)&M[i]; return f^t^(t<<sh);
}
static int SJT[119];   // sequence of adjacent swaps visiting all 120 permutations
void initSJT(){ // Steinhaus-Johnson-Trotter for 5 elements
    int p[5]={0,1,2,3,4}, dir[5]={-1,-1,-1,-1,-1}; int k=0;
    while(true){ int mi=-1; for(int i=0;i<5;i++){ int j=i+dir[i]; if(j>=0&&j<5&&p[j]<p[i]&&(mi<0||p[i]>p[mi])) mi=i; }
        if(mi<0) break; int j=mi+dir[mi]; SJT[k++]=min(mi,j); int v=p[mi]; swap(p[mi],p[j]); swap(dir[mi],dir[j]);
        for(int i=0;i<5;i++) if(p[i]>v) dir[i]=-dir[i]; }
    if(k!=119){ fprintf(stderr,"SJT error %d\n",k); exit(1);} }
static inline u32 canon(u32 f){ u32 m=f; for(int k=0;k<119;k++){ f=swapadj(f,SJT[k]); if(f<m) m=f; } return m; }
int main(int argc,char**argv){
    if(argc<3){ fprintf(stderr,"usage: lib5 Tmax out.bin [threads]\n"); return 1; }
    int TMAX=lround(atof(argv[1])*1000); if(argc>3) omp_set_num_threads(atoi(argv[3]));
    initSJT();
    BM=(u64*)calloc(1ull<<26,8);
    const int D_INV=22048,D_N2=27886,D_N3=34767,D_N4=44487,D_O21=32651,D_O22=54596,D_NOR=40650;
    const int DS[7]={D_INV,D_N2,D_N3,D_N4,D_O21,D_O22,D_NOR};
    vector<u32> ALL;                 // all functions in order of time
    vector<int> LT; vector<size_t> LBEG, LEND; vector<vector<u32>> LREP;   // levels
    set<int> pend; pend.insert(0); size_t TOT=0;
    auto t0=chrono::steady_clock::now();
    FILE* fo=fopen(argv[2],"wb");
    while(!pend.empty()){
        int t=*pend.begin(); pend.erase(pend.begin()); if(t>TMAX) break;
        int nth=omp_get_max_threads(); vector<vector<u32>> NEWT(nth);
        const bool top = t > TMAX-D_N2;      // top levels: operands never needed again -> keep balanced functions only
        if(t==0){ for(u32 v: {0xAAAAAAAAu,0xCCCCCCCCu,0xF0F0F0F0u,0xFF00FF00u,0xFFFF0000u}) if(testset(v)) NEWT[0].push_back(v); }
        double work=0;
        for(int ci=0;ci<7;ci++){
            if(top && ci==0) continue;       // ~a never lowers min(t(f),t(~f))
            int s=t-DS[ci]; int li=-1; for(size_t i=0;i<LT.size();i++) if(LT[i]==s) li=i; if(li<0) continue;
            const vector<u32>& ER=LREP[li]; size_t nA=LEND[li], nB=LBEG[li]; const u32* A=ALL.data();
            const u32* E=A+nB; size_t nE=nA-nB; (void)E; (void)nE;
            #pragma omp parallel for schedule(dynamic,1) reduction(+:work)
            for(size_t ie=0; ie<ER.size(); ie++){
                vector<u32>& out=NEWT[omp_get_thread_num()]; u32 a=ER[ie];
                #define EMIT(r) { u32 _r=(r); if((!top || __builtin_popcount(_r)==16) && !test(_r) && testset(_r)) out.push_back(_r); }
                switch(ci){
                case 0: EMIT(~a); work+=1; break;
                case 1: for(size_t j=0;j<nA;j++) EMIT(~(a&A[j])); work+=nA; break;
                case 6: for(size_t j=0;j<nA;j++) EMIT(~(a|A[j])); work+=nA; break;
                case 2: for(size_t j=0;j<nA;j++){ u32 ab=a&A[j]; if(top && __builtin_popcount(ab)<16) continue; for(size_t k=j;k<nA;k++) EMIT(~(ab&A[k])); } work+=double(nA)*nA/2; break;
                case 3: for(size_t j=0;j<nA;j++){ u32 ab=a&A[j]; if(top && __builtin_popcount(ab)<16) continue; for(size_t k=j;k<nA;k++){ u32 abc=ab&A[k]; if(top && __builtin_popcount(abc)<16) continue; for(size_t l=k;l<nA;l++) EMIT(~(abc&A[l])); } } work+=double(nA)*nA*nA/6; break;
                case 4: // OAI21 = ~((p|q)&c): a as c with p<=q any; a as p with q any (<=s), c any (<=s)
                    if(!top || __builtin_popcount(a)>=16) for(size_t j=0;j<nA;j++){ u32 p=A[j]; for(size_t k=j;k<nA;k++) EMIT(~((p|A[k])&a)); }
                    for(size_t j=0;j<nA;j++){ u32 pq=a|A[j]; if(top && __builtin_popcount(pq)<16) continue; for(size_t k=0;k<nA;k++) EMIT(~(pq&A[k])); }
                    work+=1.5*double(nA)*nA; break;
                case 5: // OAI22 = ~((a|b)&(c|d))
                    for(size_t j=0;j<nA;j++){ u32 ab=a|A[j]; if(top && __builtin_popcount(ab)<16) continue; for(size_t k=0;k<nA;k++){ u32 c=A[k]; for(size_t l=k;l<nA;l++) EMIT(~(ab&(c|A[l]))); } }
                    work+=double(nA)*nA*nA/2; break;
                }
            }
        }
        // closure under variable permutations
        vector<u32> N0; for(auto& v: NEWT){ N0.insert(N0.end(),v.begin(),v.end()); vector<u32>().swap(v); }
        if(N0.empty()) continue;
        vector<u32> reps; size_t n0=N0.size();
        for(size_t i=0;i<n0;i++){ u32 f=N0[i], m=f; for(int k=0;k<119;k++){ f=swapadj(f,SJT[k]); if(f<m) m=f; if(testset(f)) N0.push_back(f); } reps.push_back(m); }
        sort(reps.begin(),reps.end()); reps.erase(unique(reps.begin(),reps.end()),reps.end());
        sort(N0.begin(),N0.end());
        if(!top){ LT.push_back(t); LBEG.push_back(ALL.size()); ALL.insert(ALL.end(),N0.begin(),N0.end()); LEND.push_back(ALL.size()); LREP.push_back(reps); }
        TOT+=N0.size();
        for(u32 f: N0){ int32_t tt=t; fwrite(&f,4,1,fo); fwrite(&tt,4,1,fo); }
        fflush(fo);
        if(!top) for(int d: DS) if(t+d<=TMAX) pend.insert(t+d);
        double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
        printf("t=%8.3f %s new=%10zu reps=%8zu total=%11zu work=%.3g elapsed=%.1fs\n",t/1000.0,top?"top(balanced only)":"full",N0.size(),reps.size(),TOT,work,el); fflush(stdout);
    }
    fclose(fo);
}
