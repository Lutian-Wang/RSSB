#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using W=uint32_t;
int n,N,targets[3][2],nt,best[3]={999999,999999,999999},cost[65536],degree_floor=0;
unsigned long long completed=0;
array<W,5> columns{},linear{};
array<W,32> chars{};
array<int,32> tab{};
void outcome(){
    ++completed;int t=0;for(int j=0;j<n;++j)t=max(t,cost[columns[j]]);
    if(t>=*max_element(best,best+nt))return;
    int du=0,lin=0,deg=n,fp=0;
    for(int a=1;a<N;++a){int row[32]{};for(int x=0;x<N;++x)du=max(du,++row[tab[x]^tab[x^a]]);}
    bool possible=false;for(int z=0;z<nt;++z)if(t<best[z]&&du<=targets[z][0])possible=true;
    if(!possible)return;
    for(int b=1;b<N;++b){
        W f=0;for(int i=0;i<n;++i)if(b>>i&1)f^=columns[i];
        for(int a=1;a<N;++a)lin=max(lin,abs(N-2*popcount(f^chars[a])));
        for(int i=0;i<n;++i)f^=(f<<(1<<i))&chars[1<<i];
        int d=0;while(f){d=max(d,popcount(countr_zero(f)*1u));f&=f-1;}deg=min(d,deg);
    }
    for(int x=0;x<N;++x)fp+=tab[x]==x;
    for(int z=0;z<nt;++z)if(t<best[z]&&du<=targets[z][0]&&lin<=targets[z][1]&&deg>=degree_floor){
        best[z]=t;printf("HIT %d %d %d %d %d %d %d %d",n,targets[z][0],targets[z][1],t,du,lin,deg,fp);
        for(int x=0;x<N;++x)printf(" %d",tab[x]);puts("");fflush(stdout);
    }
}
void set_pair(int x,int y){for(int i=0;i<n;++i)if(y>>i&1)columns[i]^=1u<<x;}
void enumerate(unsigned available){
    if(!available){outcome();return;}
    int x=countr_zero(available);unsigned rest=available^(1u<<x);
    tab[x]=x;set_pair(x,x);enumerate(rest);set_pair(x,x);
    for(auto r=rest;r;r&=r-1){int y=countr_zero(r);
        tab[x]=y;tab[y]=x;set_pair(x,y);set_pair(y,x);
        enumerate(rest^(1u<<y));
        set_pair(y,x);set_pair(x,y);
    }
}
int main(int argc,char**argv){
    if(argc!=3&&argc!=4)return 1;if(argc==4)degree_floor=atoi(argv[3]);n=atoi(argv[1]);N=1<<n;FILE* f=fopen(argv[2],"rb");if(!f)return 2;
    for(int i=0;i<65536;++i){if(fread(cost+i,4,1,f)!=1)return 3;fseek(f,9,SEEK_CUR);}fclose(f);
    if(n==3){for(int x=0;x<256;++x)cost[x]=cost[x|(x<<8)];nt=1;targets[0][0]=2;targets[0][1]=4;}
    else if(n==4){nt=3;targets[0][0]=4;targets[0][1]=8;targets[1][0]=6;targets[1][1]=8;targets[2][0]=8;targets[2][1]=16;}
    else return 1;
    for(int a=0;a<N;++a)for(int x=0;x<N;++x)if(popcount(unsigned(a&x))&1)chars[a]|=1u<<x;
    enumerate((1u<<N)-1);
    printf("COMPLETE %d %llu",n,completed);for(int j=0;j<nt;++j)printf(" %d",best[j]);puts("");
}
