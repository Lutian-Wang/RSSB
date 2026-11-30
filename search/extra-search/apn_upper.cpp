#include "shortlib.hpp"
#include <immintrin.h>
#include <fstream>
int fourcost[65536],columns[5],timebest=999999,nearbest=6;
W splitmask[5],swappattern[5];
int fi[32];Lib library;FILE* output;unsigned long long bases=0,translations=0;
int gf(int a,int b){int s=0;for(;b;b>>=1){if(b&1)s^=a;a<<=1;if(a&32)a^=37;}return s;}
W compact(W w,W mask){
#ifdef __BMI2__
    return _pext_u32(w,mask);
#else
    W r=0;int j=0;for(;mask;mask&=mask-1,++j)if(w&(mask&-mask))r|=1u<<j;return r;
#endif
}
void scan(){
    int map[32]{},back[32]{},s[32];W col[5][32]{};
    for(int x=1;x<32;++x){map[x]=map[x&(x-1)]^columns[countr_zero(unsigned(x))];back[map[x]]=x;}
    for(int x=0;x<32;++x){s[x]=back[fi[map[x]]];for(int k=0;k<5;++k)col[k][0]|=W((s[x]>>k)&1)<<x;}
    for(int j=0;j<5;++j)for(int a=1;a<32;++a){int k=countr_zero(unsigned(a));
        W w=col[j][a&(a-1)];int u=1<<k;col[j][a]=((w&splitmask[k])>>u)|((w&~splitmask[k])<<u);}
    for(int a=0;a<32;++a){
        int t=0,mixed=0,chosen[5],timing[5];++translations;
        for(int j=0;j<5;++j){
            W f=(a>>j&1)?~col[j][a]:col[j][a];int s0=library.time(f);chosen[j]=-1;
            if(s0>cap){++mixed;
                for(int k=0;k<5;++k){W hi=compact(f,splitmask[k]),lo=compact(f,~splitmask[k]);
                    int v=max({fourcost[hi],fourcost[lo],22048})+2*27886;
                    if(v<s0){s0=v;chosen[j]=k;}}
            }
            timing[j]=s0;t=max(t,s0);
        }
        if(t<timebest||(t==timebest&&mixed<nearbest)){
            timebest=t;nearbest=mixed;fprintf(output,"upper %d outside_library %d translate %d basis",t,mixed,a);
            for(int p:columns)fprintf(output," %d",p);fprintf(output," mux");
            for(int c:chosen)fprintf(output," %d",c);fprintf(output," delays");
            for(int c:timing)fprintf(output," %d",c);fprintf(output," S");
            for(int x=0;x<32;++x)fprintf(output," %d",s[x^a]^a);fprintf(output,"\n");fflush(output);
        }
    }++bases;
}
void extend(int n,int next,W span){
    if(n==5){scan();return;}
    for(int a=next;a<32;++a)if(!(span>>a&1)){
        W s=span;for(W w=span;w;w&=w-1)s|=W(1)<<(countr_zero(w)^a);
        columns[n]=a;extend(n+1,a+1,s);}
}
int main(int argc,char**argv){
    if(argc!=4)return 1;library.load(argv[1]);FILE* f=fopen(argv[2],"rb");if(!f)return 2;
    for(int i=0;i<65536;++i){if(fread(fourcost+i,4,1,f)!=1)return 2;fseek(f,9,SEEK_CUR);}fclose(f);
    for(int a=1;a<32;++a)for(int b=1;b<32;++b)if(gf(a,b)==1)fi[a]=b;
    for(int j=0;j<5;++j)for(int i=0;i<32;++i)if(i>>j&1)splitmask[j]|=W(1)<<i;
    output=fopen(argv[3],"w");extend(0,1,1);printf("COMPLETE %llu unordered bases %llu affine conjugates best_upper=%d fs\n",bases,translations,timebest);
}
