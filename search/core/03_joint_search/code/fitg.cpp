// Synthesize the generator of S^-1 (or of S) for a fixed RSSB S under latency T.
// usage: fitg lib T shapefile resfile which(inv|fwd) iters seed restarts out
#include "tree.h"
void serial(const Tree& T,int id,FILE* o){
    const Node& x=T.n[id];
    if(x.g==G_LEAF) fprintf(o,"L %d %d ",x.sub,x.f);
    else { fprintf(o,"C %d ",x.g); for(int i=0;i<x.nch;i++) serial(T,x.ch[i],o); }
}
int main(int argc,char**argv){
    LIB.load(argv[1]); TBUD=lround(atof(argv[2])*1000);
    CELLS={2,3,4,5,6,7,8};
    char shp[100000]; FILE* fs=fopen(argv[3],"r"); fscanf(fs,"%s",shp); fclose(fs);
    uint8_t S[256]; { FILE* fr=fopen(argv[4],"r"); char tag[8]; fscanf(fr,"%s",tag); for(int x=0;x<256;x++){int v; fscanf(fr,"%d",&v); S[x]=v;} fclose(fr); }
    string which=argv[5]; long iters=atol(argv[6]); rng.seed(atoll(argv[7])); int R=atoi(argv[8]); string out=argv[9];
    uint8_t tab[256]; if(which=="inv"){ for(int x=0;x<256;x++) tab[S[x]]=x; } else memcpy(tab,S,256);
    TT tgt={{0,0,0,0}}; for(int x=0;x<256;x++) if(tab[x]&1) tgt.w[x>>6]|=1ull<<(x&63);
    FIXED=true; double PR= getenv("PREFIT")?atof(getenv("PREFIT")):0.1;
    int gbest=999;
    for(int r=0;r<R;r++){
        Tree C=shapeTree(shp,TBUD); int cur=tt_pop(tt_xor(C.n[C.root].val,tgt)); int best=cur; Tree bt=C;
        for(long it=0;it<iters;it++){
            double temp=3.0*pow(0.02,double(it)/iters);
            Tree sv=C; if(urand()<PR) refitLeaf(C,tgt); else mutate(C);
            int h=tt_pop(tt_xor(C.n[C.root].val,tgt));
            if(h<=cur || urand()<exp(-(h-cur)/temp)){ cur=h; if(h<best){best=h; bt=C;} } else C=sv;
            if(best==0) break;
        }
        fprintf(stderr,"restart %d: best hd=%d\n",r,best);
        if(best<gbest){ gbest=best; }
        if(best==0){ FILE* o=fopen(out.c_str(),"w"); fprintf(o,"S"); for(int x=0;x<256;x++) fprintf(o," %d",S[x]); fprintf(o,"\n%s ", which=="inv"?"D":"C"); serial(compact(bt),0,o); fprintf(o,"\n"); fclose(o); break; }
    }
    printf("%s T=%s best hd=%d\n",which.c_str(),argv[2],gbest);
}
