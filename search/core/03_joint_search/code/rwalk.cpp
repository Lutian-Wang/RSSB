// Walk inside the set of bijective rotation-symmetric S-boxes whose generator
// f is computed by a latency-bounded formula (latency <= T by construction).
// Phase 1: find any formula f with S_f bijective.  Phase 2: SA on DU/NL cost,
// rejecting every move that breaks bijectivity.
#include "tree.h"

int ORBREP[256]; vector<int> REPS;
void initOrbits(){ for(int x=0;x<256;x++){ int m=x; for(int k=1;k<8;k++) m=min(m,rotl8(x,k)); ORBREP[x]=m; }
    for(int x=1;x<256;x++) if(ORBREP[x]==x) REPS.push_back(x); }
void buildS(const TT& f,uint8_t* S){
    uint8_t fb[256]; for(int x=0;x<256;x++) fb[x]=tt_get(f,x);
    for(int x=0;x<256;x++){ int y=0; for(int i=0;i<8;i++) y|=fb[rotr8(x,i)]<<i; S[x]=y; }
}
int collisions(const uint8_t* S){ int c[256]={0}; for(int x=0;x<256;x++) c[S[x]]++; int s=0; for(int v=0;v<256;v++) s+=c[v]*(c[v]-1)/2; return s; }
int XW=64, YD=8; double WD=8.0;
struct Crypto { double c; int du; int mw; };
Crypto crypto(const uint8_t* S){
    Crypto r; r.c=0; r.du=0; r.mw=0; int ct[256]; int a[256];
    for(int d: REPS){ memset(ct,0,sizeof ct); for(int x=0;x<256;x++) ct[S[x]^S[x^d]]++;
        for(int b=1;b<256;b++){ r.du=max(r.du,ct[b]); if(ct[b]>YD-4){ double e=ct[b]-(YD-4); r.c+=WD*e*e*e; } } }
    for(int u: REPS){ for(int x=0;x<256;x++) a[x]=(__builtin_popcount(u&S[x])&1)?-1:1; fwht(a);
        for(int w=0;w<256;w++){ int v=abs(a[w]); r.mw=max(r.mw,v); if(v>XW-24){ double e=(v-(XW-24))/4.0; r.c+=e*e*e; } } }
    return r;
}
void serial(const Tree& T,int id,FILE* o){
    const Node& x=T.n[id];
    if(x.g==G_LEAF) fprintf(o,"L %d %d ",x.sub,x.f);
    else { fprintf(o,"C %d ",x.g); for(int i=0;i<x.nch;i++) serial(T,x.ch[i],o); }
}
int main(int argc,char**argv){
    if(argc<7){ fprintf(stderr,"usage: rwalk lib T cells iters seed out\n"); return 1; }
    LIB.load(argv[1]); TBUD=lround(atof(argv[2])*1000);
    { string s=argv[3]; size_t p=0; while(p<s.size()){ size_t q=s.find(',',p); if(q==string::npos) q=s.size(); CELLS.push_back(atoi(s.substr(p,q-p).c_str())); p=q+1; } }
    long iters=atol(argv[4]); rng.seed(atoll(argv[5])); string out=argv[6];
    if(getenv("XW")) XW=atoi(getenv("XW")); if(getenv("YD")) YD=atoi(getenv("YD")); if(getenv("WD")) WD=atof(getenv("WD"));
    if(getenv("PEXP")) PEXP=atof(getenv("PEXP")); if(getenv("MAXN")) MAXNODES=atoi(getenv("MAXN"));
    double T0= getenv("T0")?atof(getenv("T0")):3000, T1= getenv("T1")?atof(getenv("T1")):1;
    initOrbits();
    if(getenv("SUBS")){ string s=getenv("SUBS"); size_t p=0; while(p<s.size()){ size_t q=s.find(',',p); if(q==string::npos) q=s.size(); int m=strtol(s.substr(p,q-p).c_str(),nullptr,16); for(int i=0;i<70;i++){ int mm=0; for(int k=0;k<4;k++) mm|=1<<SUB.v[i][k]; if(mm==m) ALLOWSUB.push_back(i);} p=q+1; } fprintf(stderr,"allowed subsets: %zu\n",ALLOWSUB.size()); }
    Tree C;
    if(getenv("SHAPE")){ FIXED=true; C=shapeTree(getenv("SHAPE"),TBUD); } else { C.root=newnode(C,TBUD,0); evalAll(C,0); }
    uint8_t S[256];
    // phase 1
    buildS(C.n[C.root].val,S); int col=collisions(S); long p1=0;
    while(col>0){ Tree sv=C; mutate(C); if((int)C.n.size()>4*MAXNODES) C=compact(C); buildS(C.n[C.root].val,S); int c2=collisions(S);
        if(c2<=col || urand()<exp(-(c2-col)/1.5)) col=c2; else C=sv; p1++; if(p1>50000000){ printf("phase1 failed\n"); return 0; } }
    fprintf(stderr,"phase1 done after %ld moves\n",p1);
    buildS(C.n[C.root].val,S); Crypto cr=crypto(S); Crypto best=cr; Tree bestT=compact(C); uint8_t bestS[256]; memcpy(bestS,S,256);
    long acc=0, bij=0;
    for(long it=0; it<iters; it++){
        double temp=T0*pow(T1/T0,double(it)/iters);
        Tree sv=C; mutate(C); if((int)C.n.size()>4*MAXNODES) C=compact(C);
        buildS(C.n[C.root].val,S);
        if(collisions(S)){ C=sv; continue; }
        bij++;
        Crypto c2=crypto(S);
        if(c2.c<=cr.c || urand()<exp(-(c2.c-cr.c)/temp)){ cr=c2; acc++;
            if(c2.c<best.c){ best=c2; bestT=compact(C); memcpy(bestS,S,256); } }
        else C=sv;
        if((it%(iters/20))==0) fprintf(stderr,"it=%ld T=%.1f bijmoves=%ld acc=%ld cur DU=%d NL=%d c=%.0f | best DU=%d NL=%d c=%.0f nodes=%d\n",it,temp,bij,acc,cr.du,128-cr.mw/2,cr.c,best.du,128-best.mw/2,best.c,countNodes(C,0));
    }
    printf("BEST DU=%d NL=%d cost=%.0f\n",best.du,128-best.mw/2,best.c);
    FILE* o=fopen(out.c_str(),"w"); fprintf(o,"S"); for(int x=0;x<256;x++) fprintf(o," %d",bestS[x]); fprintf(o,"\nC "); serial(bestT,0,o); fprintf(o,"\n"); fclose(o);
}
