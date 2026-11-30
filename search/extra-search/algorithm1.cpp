#include "shortlib.hpp"
int nA,NA,capA,degree_minimum,delayA[65536];W active_mask;
vector<W> fastA;
array<array<int,16>,24> permsA;
int nperms;W columnsA[5],linA[16];int singleL[65536],singleD[65536];
unsigned long long bijsets,phases,actualinv;map<pair<int,int>,int> bestA;
void testA(const array<W,16>& sums){
    ++bijsets;int du=0,l=0,md=nA;int S[16]{};
    for(int j=0;j<nA;++j)for(int x=0;x<NA;++x)S[x]|=((columnsA[j]>>x)&1)<<j;
    for(int a=1;a<NA;++a){int ct[16]{};for(int x=0;x<NA;++x)du=max(du,++ct[S[x]^S[x^a]]);
        l=max(l,singleL[sums[a]]);md=min(md,singleD[sums[a]]);}
    if(du>(nA==3?2:8)||l>(nA==3?4:16)||md<degree_minimum)return;
    int time[16]{};
    for(int pol=0;pol<NA;++pol)for(int j=0;j<nA;++j)time[pol]=max(time[pol],delayA[(pol>>j&1)?active_mask^columnsA[j]:columnsA[j]]);
    for(int p=0;p<nperms;++p){int t[16];for(int x=0;x<NA;++x)t[x]=permsA[p][S[x]];
        for(int k=0;k<NA;++k){int c=permsA[p][k];if(time[k]>capA)continue;++phases;
            if(t[c]!=c)continue;bool ok=true;for(int x=0;x<NA;++x)if((t[t[x]^c]^c)!=x){ok=false;break;}if(!ok)continue;++actualinv;
            for(auto& [key,v]:bestA)if(du<=key.first&&l<=key.second)v=min(v,time[k]);}
    }
}
void visitA(int k,int start,const array<W,16>& previous){
    if(k==nA){testA(previous);return;}
    for(int i=start;i<int(fastA.size());++i){
        W w=fastA[i];auto next=previous;bool ok=true;
        for(int j=0;j<(1<<k);++j){W f=previous[j]^w;if(popcount(f)!=NA/2){ok=false;break;}next[(1<<k)|j]=f;}
        if(ok){columnsA[k]=w;visitA(k+1,i+1,next);}
    }
}
int main(int argc,char**argv){
    if(argc!=4&&argc!=5)return 1;nA=atoi(argv[1]);NA=1<<nA;capA=atoi(argv[2]);active_mask=(1u<<NA)-1;
    if(argc==5)degree_minimum=atoi(argv[4]);
    FILE*f=fopen(argv[3],"rb");if(!f)return 2;
    for(int i=0;i<65536;++i){if(fread(delayA+i,4,1,f)!=1)return 2;fseek(f,9,SEEK_CUR);}fclose(f);
    if(nA==3){for(int i=0;i<256;++i)delayA[i]=delayA[i|(i<<8)];bestA[{2,4}]=INF;}
    else{bestA[{4,8}]=bestA[{6,8}]=bestA[{8,16}]=INF;}
    array<int,4> p{0,1,2,3};do{for(int x=0;x<NA;++x)for(int j=0;j<nA;++j)permsA[nperms][x]|=((x>>j)&1)<<p[j];++nperms;}while(next_permutation(p.begin(),p.begin()+nA));
    for(int a=0;a<NA;++a)for(int x=0;x<NA;++x)if(popcount(unsigned(a&x))%2)linA[a]|=1u<<x;
    for(W w=0;w<=active_mask;++w)if(popcount(w)==NA/2){
        if(!(w&1)&&min(delayA[w],delayA[w^active_mask])<=capA)fastA.push_back(w);
        for(int a=0;a<NA;++a)singleL[w]=max(singleL[w],abs(NA-2*popcount(w^linA[a])));
        W anf=w;for(int j=0;j<nA;++j)anf^=(anf<<(1<<j))&linA[1<<j];
        for(int x=0;x<NA;++x)if(anf>>x&1)singleD[w]=max(singleD[w],popcount(unsigned(x)));
    }
    visitA(0,0,{});for(const auto& [key,val]:bestA)printf("n=%d U=%d L=%d optimum=%d fs\n",nA,key.first,key.second,val);
    printf("COMPLETE normalized_functions=%zu bijective_sets=%llu tested_in_budget_ordered_polarities=%llu involutive=%llu\n",fastA.size(),bijsets,phases,actualinv);
}
