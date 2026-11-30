// Can an S-box affine equivalent to the AES S-box (inversion in GF(2^8)) be faster than 208.424 ps?
// Every coordinate of A o Inv o B is g(Mx) (+ constant) for one fixed component g of the inversion and an
// invertible 8x8 matrix M, because all nonzero components of the inversion are linearly equivalent.
// This program searches M and a latency-bounded formula with a fixed top structure (shape) simultaneously:
// simulated annealing on the Hamming distance between g(Mx)+c and the formula, with moves on the leaves
// (random change, exact single-leaf refit) and on M (elementary column additions keep M invertible).
// HD = 0 means: this coordinate function of the affine class has latency <= T.
// usage: affit lib T shapefile iters seed restarts out   env: FIXM=1 (M = identity, real AES coordinate COORD), PM, PREFIT
#include "tree.h"
// extra mode: env TT=<256 chars 0/1> fits that fixed truth table (bit x = f(x)).
static uint8_t INVT[256], AES[256];
static int gmul(int a,int b){ int r=0; while(b){ if(b&1) r^=a; a<<=1; if(a&0x100) a^=0x11B; b>>=1; } return r; }
void serial(const Tree& T,int id,FILE* o){ const Node& x=T.n[id]; if(x.g==G_LEAF) fprintf(o,"L %d %d ",x.sub,x.f); else { fprintf(o,"C %d ",x.g); for(int i=0;i<x.nch;i++) serial(T,x.ch[i],o); } }
int main(int argc,char**argv){
    if(argc<8){ fprintf(stderr,"usage: affit lib T shapefile iters seed restarts out\n"); return 1; }
    LIB.load(argv[1]); TBUD=lround(atof(argv[2])*1000); CELLS={2,3,4,5,6,7,8};
    char* shp=(char*)malloc(1<<20); FILE* fs=fopen(argv[3],"r"); if(fscanf(fs,"%s",shp)!=1) return 1; fclose(fs);
    long iters=atol(argv[4]); rng.seed(atoll(argv[5])); int R=atoi(argv[6]); string out=argv[7];
    for(int x=1;x<256;x++) for(int y=1;y<256;y++) if(gmul(x,y)==1) INVT[x]=y; INVT[0]=0;
    for(int x=0;x<256;x++){ int y=INVT[x], r=y; for(int k=1;k<5;k++) r^=((y<<k)|(y>>(8-k)))&255; AES[x]=r^0x63; }
    const char* tts=getenv("TT"); bool fixm=getenv("FIXM")!=nullptr || tts; int coord= getenv("COORD")?atoi(getenv("COORD")):0;
    int comp= getenv("COMP")?atoi(getenv("COMP")):(1<<coord), pol= getenv("POL")?atoi(getenv("POL")):0;   // target = comp . AES(x) + pol
    double PM= getenv("PM")?atof(getenv("PM")):0.03, PR= getenv("PREFIT")?atof(getenv("PREFIT")):0.1;
    FIXED=true; int gbest=999;
    for(int r=0;r<R;r++){
        uint8_t col[8]; for(int j=0;j<8;j++) col[j]=1<<j; int cst=0;
        if(!fixm) for(int k=0;k<200;k++){ int i=irand(8),j=irand(8); if(i!=j) col[i]^=col[j]; }
        auto target=[&](const uint8_t* c,int k)->TT{ TT f={{0,0,0,0}}; for(int x=0;x<256;x++){ int v; if(tts) v=tts[x]-'0'; else if(fixm) v=(__builtin_popcount(AES[x]&comp)&1)^pol; else { int y=0; for(int j=0;j<8;j++) if((x>>j)&1) y^=c[j]; v=(INVT[y]&1)^k; } if(v) f.w[x>>6]|=1ull<<(x&63); } return f; };
        TT tgt=target(col,cst);
        Tree C=shapeTree(shp,TBUD); int cur=tt_pop(tt_xor(C.n[C.root].val,tgt)); int best=cur; Tree bt=C; uint8_t bcol[8]; memcpy(bcol,col,8); int bc=cst;
        for(long it=0;it<iters;it++){
            double temp=3.0*pow(0.02,double(it)/iters);
            if(!fixm && urand()<PM){
                uint8_t c2[8]; memcpy(c2,col,8); int k2=cst; int i=irand(8),j=irand(8);
                if(irand(10)==0) k2^=1; else { if(i==j) continue; if(irand(4)==0) swap(c2[i],c2[j]); else c2[i]^=c2[j]; }
                TT t2=target(c2,k2); int h=tt_pop(tt_xor(C.n[C.root].val,t2));
                if(h<=cur || urand()<exp(-(h-cur)/temp)){ memcpy(col,c2,8); cst=k2; tgt=t2; cur=h; if(h<best){ best=h; bt=C; memcpy(bcol,col,8); bc=cst; } }
            } else {
                Tree sv=C; if(urand()<PR) refitLeaf(C,tgt); else mutate(C);
                int h=tt_pop(tt_xor(C.n[C.root].val,tgt));
                if(h<=cur || urand()<exp(-(h-cur)/temp)){ cur=h; if(h<best){ best=h; bt=C; memcpy(bcol,col,8); bc=cst; } } else C=sv;
            }
            if(best==0) break;
        }
        fprintf(stderr,"restart %d: best hd=%d\n",r,best); if(best<gbest) gbest=best;
        if(best==0){ FILE* o=fopen(out.c_str(),"w"); if(tts) fprintf(o,"TT %s\nC ",tts); else if(fixm) fprintf(o,"AESCOMP %d POL %d\nC ",comp,pol); else { fprintf(o,"M"); for(int j=0;j<8;j++) fprintf(o," %d",bcol[j]); fprintf(o,"\nK %d\nC ",bc); } serial(compact(bt),0,o); fprintf(o,"\n"); fclose(o); break; }
    }
    printf("T=%s %s best hd=%d\n",argv[2],fixm?"fixed AES coordinate":"free M",gbest);
}
