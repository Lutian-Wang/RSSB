#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Word=std::uint32_t;
using Byte=std::uint8_t;
using Table=std::array<Byte,256>;
struct Gen { int mask; Word f; int fs; };
int rot(int x,int k){k&=7;return ((x<<k)|(x>>(8-k)))&255;}
Word full(int k){return k==5?~Word{0}:(Word{1}<<(1<<k))-1;}
std::array<std::array<Byte,256>,256> index_for;
std::array<std::array<int,256>,8> turns;
void prepare(){
    for(unsigned m=0;m<256;++m)for(unsigned x=0;x<256;++x){
        unsigned k=0,v=0;
        for(unsigned i=0;i<8;++i)if(m>>i&1){v|=((x>>i)&1)<<k;++k;}
        index_for[m][x]=Byte(v);
    }
    for(int j=0;j<8;++j)for(int x=0;x<256;++x)turns[j][x]=rot(x,-j);
}
int bit(const Gen& g,int x){return (g.f>>index_for[g.mask][x])&1u;}
Table materialize(const std::vector<Gen>& gs){
    int r=int(gs.size());Table s{};
    for(int j=0;j<r;++j)for(int k=0;k<8;k+=r)for(int x=0;x<256;++x)
        s[x]|=Byte(bit(gs[j],turns[k][x])<<(k+j));
    return s;
}
bool bijective(const Table& s){
    std::array<Byte,256> used{};
    for(Byte y:s)if(used[y]++)return false;
    return true;
}
int period(const Table& s){
    for(int k:{1,2,4,8}){
        bool ok=true;for(int x=0;x<256&&ok;++x)ok=s[rot(x,k)]==rot(s[x],k);
        if(ok)return k;
    }
    return 8;
}
struct Scores {int du,lin,degree;};
int differential(const Table& s,int r,int stop){
    int du=0;
    for(int a=1;a<256;++a){
        bool first=true;for(int j=r;j<8;j+=r)if(rot(a,j)<a){first=false;break;}
        if(!first)continue;
        std::array<unsigned short,256> row{};
        for(int x=0;x<256;++x){
            int v=++row[s[x]^s[x^a]];
            if(v>stop)return v;
            du=std::max(du,v);
        }
    }
    return du;
}
Scores metrics(const Table& s,int r,int du) {
    int lin=0,degree=8;
    for(unsigned u=1;u<256;++u){
        bool first=true;for(int j=r;j<8;j+=r)if(rot(u,j)<int(u)){first=false;break;}
        if(!first)continue;
        int a[256];Byte anf[256];
        for(int x=0;x<256;++x){anf[x]=std::popcount(u&s[x])&1;a[x]=1-2*anf[x];}
        for(int h=1;h<256;h*=2)for(int b=0;b<256;b+=2*h)for(int t=b;t<b+h;++t){
            int p=a[t],q=a[t+h];a[t]=p+q;a[t+h]=p-q;anf[t+h]^=anf[t];
        }
        for(int z:a)lin=std::max(lin,std::abs(z));
        int d=0;for(unsigned x=0;x<256;++x)if(anf[x])d=std::max(d,std::popcount(x));
        degree=std::min(degree,d);
    }
    return {du,lin,degree};
}
std::uint64_t key(Gen g){return (std::uint64_t(g.mask)<<32)|g.f;}
Gen shifted(Gen g,int k){
    // g'(x)=g(rho^{-k} x), with ascending pin order in both supports.
    Gen out{rot(g.mask,k),0,g.fs};
    for(int x=0;x<256;++x)if(bit(g,turns[k&7][x]))out.f|=Word{1}<<index_for[out.mask][x];
    return out;
}
struct Library{
    std::array<int,65536> small{};
    std::vector<std::pair<Word,int>> five;
    void load4(const char* path){
        std::ifstream file(path,std::ios::binary);
        for(auto& t:small){file.read(reinterpret_cast<char*>(&t),4);file.ignore(9);}
        if(!file)std::exit(2);
    }
    void load5(const char* path){
        std::ifstream file(path,std::ios::binary);
        std::array<Word,2> item;five.reserve(28126395);
        while(file.read(reinterpret_cast<char*>(item.data()),8)){
            Word f=item[0];if(std::popcount(f)!=16||item[1]>115200)continue;
            int polarity=f&1u;five.emplace_back(polarity?~f:f,int(item[1])*2+polarity);
        }
        std::sort(five.begin(),five.end());
        five.erase(std::unique(five.begin(),five.end(),[](auto a,auto b){return a.first==b.first;}),five.end());
        if(five.size()!=21317928){std::cerr<<"Unexpected five-input library size\n";std::exit(2);}
    }
    Gen lookup(int m,Word word) const{
        int n=std::popcount(unsigned(m));Word mask=full(n);
        Word f=(word&1)?(~word&mask):word;
        if(n==4){
            if(small[f]<=small[f^mask])return {m,f,small[f]};
            return {m,f^mask,small[f^mask]};
        }
        auto it=std::lower_bound(five.begin(),five.end(),std::pair{f,0});
        if(it==five.end()||it->first!=f)return {m,0,1000000};
        return {m,(it->second&1)?~f:f,it->second/2};
    }
};
struct Recorder{
    std::ofstream hits;
    int r, best=256;long long checked=0;
    std::map<std::tuple<int,int,int>,int> fast;
    std::array<int,257> limit;
    Recorder(const std::string& p,int r):hits(p),r(r){limit.fill(128);}
    void consider(const Table& s,const std::vector<Gen>& gs,int cap){
        ++checked;
        int du=differential(s,r,cap);
        if(du>cap)return;
        auto [d,lin,degree]=metrics(s,r,du);
        int fs=0;for(auto g:gs)fs=std::max(fs,g.fs);
        auto id=std::tuple{du,lin,degree};
        if(fast.count(id)&&fast[id]<=fs)return;
        if(period(s)!=r)return;
        fast[id]=fs;best=std::min(best,du);
        hits<<r<<" "<<du<<" "<<lin<<" "<<degree<<" "<<fs;
        for(auto g:gs)hits<<" "<<g.mask<<" "<<g.f<<" "<<g.fs;
        hits<<"\n";hits.flush();
    }
};

