#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <numeric>
#include <string>
#include <tuple>
#include <vector>
using namespace std;
using W=uint32_t;using B=uint8_t;
constexpr int INF=100000000,cap=115200;
struct Entry{W word;int t[2];};
struct Lib{vector<Entry> v;
    void load(const char* file){
        vector<pair<W,int>> raw;raw.reserve(28126395);FILE* f=fopen(file,"rb");if(!f)exit(1);
        W rec[2];while(fread(rec,4,2,f)==2)if(popcount(rec[0])==16&&rec[1]<=cap){
            int p=rec[0]&1;raw.emplace_back(p?~rec[0]:rec[0],int(rec[1])*2+p);
        }fclose(f);sort(raw.begin(),raw.end());v.reserve(21317928);
        for(auto [w,packed]:raw){if(v.empty()||v.back().word!=w)v.push_back({w,{INF,INF}});
            auto& t=v.back().t[packed&1];t=min(t,packed/2);}
        for(auto& e:v){int a=e.t[0],b=e.t[1];e.t[0]=min(a,b+22048);e.t[1]=min(b,a+22048);}
        if(v.size()!=21317928)exit(2);
    }
    int time(W w)const{int p=w&1;W k=p?~w:w;
        auto i=lower_bound(v.begin(),v.end(),k,[](const Entry&e,W a){return e.word<a;});
        return i!=v.end()&&i->word==k?i->t[p]:INF;}
};
int rotate_n(int x,int k,int n){k=(k%n+n)%n;return ((x<<k)|(x>>(n-k)))&((1<<n)-1);}
int index_n(int x,int m){int y=0,b=1;for(;m;m&=m-1,b<<=1)if(x&(m&-m))y|=b;return y;}
struct MetricsN{int du,lin,deg,fp;bool inv;};
MetricsN check_n(const B* s,int n){
    int N=1<<n,du=0,lin=0,dmin=n,fp=0;bool inv=true;
    for(int x=0;x<N;++x){fp+=s[x]==x;inv&=s[s[x]]==x;}
    for(int a=1;a<N;++a){int counts[256]{};for(int x=0;x<N;++x)du=max(du,++counts[s[x]^s[x^a]]);}
    for(int b=1;b<N;++b){int walsh[256],anf[256];
        for(int x=0;x<N;++x){anf[x]=popcount(unsigned(b&s[x]))%2;walsh[x]=1-2*anf[x];}
        for(int h=1;h<N;h*=2)for(int i=0;i<N;i+=2*h)for(int j=i;j<i+h;++j){
            int p=walsh[j],q=walsh[j+h];walsh[j]=p+q;walsh[j+h]=p-q;anf[j+h]^=anf[j];}
        int d=0;for(int x=0;x<N;++x){lin=max(lin,abs(walsh[x]));if(anf[x])d=max(d,popcount(unsigned(x)));}dmin=min(dmin,d);
    }return{du,lin,dmin,fp,inv};
}
