// Layered nibble-SPN S-boxes: S = L_K o W_{K-1} o ... o W_1 o L_1,
// each L_i = two 4-bit permutations (high/low nibble), W_i = 8-bit wire permutation.
// No XOR anywhere. Boxes are drawn from latency tiers (perm4 output files).
// SA over boxes/variants/wirings minimizing a DU/NL cost.
#include "common.h"
mt19937_64 rng;
inline double urand(){ return (rng()>>11)*(1.0/9007199254740992.0); }
inline int irand(int n){ return int(rng()%uint64_t(n)); }

struct Box { uint8_t s[16]; };
vector<vector<Box>> TIER;   // per layer: list of class reps
int K;
struct State { Box b[4][2]; uint8_t W[4][8]; };   // W[i][j]: bit j of layer-i output goes to bit W[i][j] of layer i+1 input

Box variant(const Box& r){
    // random input bit perm, output bit perm, input/output complement
    int pi[4]={0,1,2,3}, po[4]={0,1,2,3}; shuffle(pi,pi+4,rng); shuffle(po,po+4,rng);
    int mi=irand(16), mo=irand(16); Box b;
    for(int x=0;x<16;x++){ int xx=0; for(int k=0;k<4;k++) if(x>>k&1) xx|=1<<pi[k]; xx^=mi;
        int y=r.s[xx]; int yy=0; for(int k=0;k<4;k++) if(y>>k&1) yy|=1<<po[k]; b.s[x]=yy^mo; }
    return b;
}
void buildS(const State& st,uint8_t* S){
    for(int x=0;x<256;x++){
        int v=x;
        for(int l=0;l<K;l++){
            int lo=st.b[l][0].s[v&15], hi=st.b[l][1].s[v>>4]; v=lo|(hi<<4);
            if(l<K-1){ int u=0; for(int j=0;j<8;j++) if(v>>j&1) u|=1<<st.W[l][j]; v=u; }
        }
        S[x]=v;
    }
}
int XW=64, YD=8;
double cost(const uint8_t* S,int& du,int& mw){
    double c=0; du=0; mw=0; int ct[256]; int a[256];
    for(int d=1;d<256;d++){ memset(ct,0,sizeof ct); for(int x=0;x<256;x++) ct[S[x]^S[x^d]]++;
        for(int b=1;b<256;b++){ du=max(du,ct[b]); if(ct[b]>YD-4){ double e=ct[b]-(YD-4); c+=8*e*e*e; } } }
    for(int u=1;u<256;u++){ for(int x=0;x<256;x++) a[x]=(__builtin_popcount(u&S[x])&1)?-1:1; fwht(a);
        for(int w=0;w<256;w++){ int v=abs(a[w]); mw=max(mw,v); if(v>XW-24){ double e=(v-(XW-24))/4.0; c+=e*e*e; } } }
    return c;
}
int main(int argc,char**argv){
    // spn K tierfile1 tierfile2 ... iters seed restarts out
    K=atoi(argv[1]); int ai=2;
    for(int l=0;l<K;l++){
        FILE* f=fopen(argv[ai++],"r"); vector<Box> v; char line[512];
        while(fgets(line,512,f)){ int du,lu,z; double t1,t2; int s[16]; char* p=line; int n;
            if(sscanf(p,"%d %d %d %lf %lf%n",&du,&lu,&z,&t1,&t2,&n)!=5) continue; p+=n;
            Box b; for(int x=0;x<16;x++){ sscanf(p,"%d%n",&s[x],&n); p+=n; b.s[x]=s[x]; }
            if(getenv("MAXDU4") && du>atoi(getenv("MAXDU4"))) continue;
            if(getenv("MAXLU4") && lu>atoi(getenv("MAXLU4"))) continue;
            v.push_back(b); }
        fclose(f); TIER.push_back(v); fprintf(stderr,"layer %d: %zu boxes\n",l,v.size());
    }
    long iters=atol(argv[ai++]); rng.seed(atoll(argv[ai++])); int restarts=atoi(argv[ai++]); string out=argv[ai++];
    if(getenv("XW")) XW=atoi(getenv("XW")); if(getenv("YD")) YD=atoi(getenv("YD"));
    double gbest=1e300; State gst; int gdu=0,gmw=0;
    for(int r=0;r<restarts;r++){
        State st;
        for(int l=0;l<K;l++) for(int h=0;h<2;h++) st.b[l][h]=variant(TIER[l][irand(TIER[l].size())]);
        for(int l=0;l<K-1;l++){ // default: 2 bits of each box to each next box
            int p[8]={0,1,2,3,4,5,6,7}; shuffle(p,p+8,rng); for(int j=0;j<8;j++) st.W[l][j]=p[j]; }
        uint8_t S[256]; buildS(st,S); int du,mw; double cur=cost(S,du,mw); double best=cur; State bst=st; int bdu=du,bmw=mw;
        double T0= getenv("T0")?atof(getenv("T0")):200.0;
        for(long it=0;it<iters;it++){
            double temp=T0*pow(1e-3,double(it)/iters);
            State s2=st; double r2=urand();
            int l=irand(K), h=irand(2);
            if(r2<0.3) s2.b[l][h]=variant(TIER[l][irand(TIER[l].size())]);
            else if(r2<0.6) { // re-variant of same box class: apply small relabel via composing random variant of itself
                s2.b[l][h]=variant(s2.b[l][h]); }
            else if(K>1){ int L=irand(K-1); int a=irand(8),b=irand(8); swap(s2.W[L][a],s2.W[L][b]); }
            buildS(s2,S); int d2,m2; double c2=cost(S,d2,m2);
            if(c2<=cur || urand()<exp(-(c2-cur)/temp)){ st=s2; cur=c2; if(c2<best){best=c2;bst=s2;bdu=d2;bmw=m2;} }
        }
        fprintf(stderr,"restart %d: cost=%.1f DU=%d maxW=%d NL=%d\n",r,best,bdu,bmw,128-bmw/2);
        if(best<gbest){gbest=best;gst=bst;gdu=bdu;gmw=bmw;}
    }
    printf("BEST DU=%d NL=%d cost=%.1f\n",gdu,128-gmw/2,gbest);
    FILE* o=fopen(out.c_str(),"w"); fprintf(o,"K %d\n",K);
    for(int l=0;l<K;l++){ for(int h=0;h<2;h++){ fprintf(o,"B %d %d",l,h); for(int x=0;x<16;x++) fprintf(o," %d",gst.b[l][h].s[x]); fprintf(o,"\n"); } }
    for(int l=0;l<K-1;l++){ fprintf(o,"W %d",l); for(int j=0;j<8;j++) fprintf(o," %d",gst.W[l][j]); fprintf(o,"\n"); }
    uint8_t S[256]; buildS(gst,S); fprintf(o,"S"); for(int x=0;x<256;x++) fprintf(o," %d",S[x]); fprintf(o,"\n"); fclose(o);
}
