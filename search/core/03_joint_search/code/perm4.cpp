// Enumerate 4-bit permutations whose coordinate functions are fast.
// For each permutation P we compute the latency of each coordinate under every
// choice of input-complement mask (inputs may arrive complemented from a
// previous layer for free) and output complement (absorbed by the next layer).
// Output: perms with max coordinate latency (best polarity, inputs positive)
// <= TMAX, with DU and LU (max |Walsh|) of the 4-bit box.
#include "common.h"
Lib4 LIB;
int main(int argc,char**argv){
    LIB.load(argv[1]); int TMAX=int(lround(atof(argv[2])*1000));
    // balanced 4-var functions with min(t(f),t(~f)) <= TMAX
    vector<uint16_t> B;
    for(int f=0;f<65536;f++){ if(__builtin_popcount(f)!=8) continue;
        int t=min(LIB.rec[f].t, LIB.rec[f^0xFFFF].t); if(t<=TMAX) B.push_back(f); }
    // canonical: keep f with f(0)=0 (complement class rep)
    vector<uint16_t> C; for(auto f:B) if(!(f&1)) C.push_back(f);
    fprintf(stderr,"balanced fast classes: %zu\n",C.size());
    long found=0; FILE* o=fopen(argv[3],"w");
    // choose 4 coordinates c0<c1<c2<c3 (as classes) forming a bijection
    int n=C.size();
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){
        uint16_t fa=C[a],fb=C[b];
        if(__builtin_popcount(fa&fb)!=4) continue;
        for(int c=b+1;c<n;c++){ uint16_t fc=C[c];
            if(__builtin_popcount(fa&fc)!=4||__builtin_popcount(fb&fc)!=4||__builtin_popcount(fa&fb&fc)!=2) continue;
            for(int d=c+1;d<n;d++){ uint16_t fd=C[d];
                uint16_t F[4]={fa,fb,fc,fd};
                int S[16]; bool seen[16]={0}; bool ok=true;
                for(int x=0;x<16;x++){ int y=0; for(int i=0;i<4;i++) y|=((F[i]>>x)&1)<<i; if(seen[y]){ok=false;break;} seen[y]=1; S[x]=y; }
                if(!ok) continue;
                // DU, LU
                int du=0; for(int dx=1;dx<16;dx++){ int ct[16]={0}; for(int x=0;x<16;x++) ct[S[x]^S[x^dx]]++; for(int q=0;q<16;q++) du=max(du,ct[q]); }
                int lu=0; for(int u=1;u<16;u++) for(int w=0;w<16;w++){ int s=0; for(int x=0;x<16;x++) s+= ((__builtin_popcount(u&S[x])+__builtin_popcount(w&x))&1)?-1:1; lu=max(lu,abs(s)); }
                int tmax=0; for(int i=0;i<4;i++) tmax=max(tmax,min(LIB.rec[F[i]].t,LIB.rec[F[i]^0xFFFF].t));
                // inverse coordinates latency
                int Si[16]; for(int x=0;x<16;x++) Si[S[x]]=x;
                int timax=0; for(int i=0;i<4;i++){ uint16_t g=0; for(int y=0;y<16;y++) if((Si[y]>>i)&1) g|=1<<y; timax=max(timax,min(LIB.rec[g].t,LIB.rec[g^0xFFFF].t)); }
                fprintf(o,"%d %d %d %.3f %.3f",du,lu,0,tmax/1000.0,timax/1000.0);
                for(int x=0;x<16;x++) fprintf(o," %d",S[x]); fprintf(o,"\n");
                found++;
            }
        }
    }
    fclose(o); fprintf(stderr,"perm classes found: %ld\n",found);
}
