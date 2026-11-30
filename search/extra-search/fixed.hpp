#pragma once
#include "common.h"
#include <array>
#include <fstream>
#include <sstream>
#include <map>
#include <numeric>
#include <iomanip>
#include <iostream>
inline Lib4 lib;
inline Subsets subsets;
using Bits=TT;
inline Bits zero_bits() { return Bits{{0,0,0,0}}; }
inline Bits ones(){return tt_not(zero_bits());}
inline int dist(Bits a,Bits b){return tt_pop(tt_xor(a,b));}
struct Random{
    uint64_t state;
    explicit Random(uint64_t seed):state(seed?seed:1){}
    uint64_t next(){auto x=state;x^=x>>12;x^=x<<25;x^=x>>27;state=x;return x*2685821657736338717ull;}
    int pick(int n){return int(uint32_t(next()>>32)*uint64_t(n)>>32);}
    double real(){return (next()>>11)*0x1.0p-53;}
};
struct LeafPool {
    int budget,count;
    vector<Bits> values;
    array<int,65536> index;
    explicit LeafPool(int b):budget(b),count(lib.count(b)){
        index.fill(-1);for(int i=0;i<count;++i)index[lib.byTime[i]]=i;
        for(int sub=0;sub<70;++sub)for(int i=0;i<count;++i)values.push_back(subsets.expand(sub,lib.byTime[i]));
    }
    int code(int sub,int truth)const{return index[truth]<0?-1:sub*count+index[truth];}
};
struct FNode{int g=0,parent=-1,pos=0,arity=0,ch[4]{},key=-1;Bits b{};};
inline Bits gate(int g,const FNode* n,const int* c){
    auto a=n[c[0]].b,b=n[c[1]].b;
    switch(g){
        case G_NAND2:return tt_not(tt_and(a,b));
        case G_NAND3:return tt_not(tt_and(tt_and(a,b),n[c[2]].b));
        case G_OAI21:return tt_not(tt_and(tt_or(a,b),n[c[2]].b));
        case G_OAI22:return tt_not(tt_and(tt_or(a,b),tt_or(n[c[2]].b,n[c[3]].b)));
        case G_NOR2:return tt_not(tt_or(a,b));
        default:std::abort();
    }
}
struct Fixed {
    const LeafPool* pool=nullptr;
    vector<FNode> n;vector<int> leaves;
    int build(const string& shape,int depth,int parent,int pos,Random& rng){
        int i=n.size();n.emplace_back();n[i].parent=parent;n[i].pos=pos;
        if(depth==int(shape.size())){
            leaves.push_back(i);n[i].key=rng.pick(pool->values.size());n[i].b=pool->values[n[i].key];
        }else{
            int g=shape[depth]-'0';n[i].g=g;n[i].arity=GARITY[g];
            for(int j=0;j<GARITY[g];++j){int k=build(shape,depth+1,i,j,rng);n[i].ch[j]=k;}
            n[i].b=gate(g,n.data(),n[i].ch);
        }return i;
    }
    Fixed(const LeafPool& p,const string& shape,Random& r):pool(&p){n.reserve(160);build(shape,0,-1,0,r);}
    void set(int id,int key){
        n[id].key=key;n[id].b=pool->values[key];
        for(int i=n[id].parent;i>=0;i=n[i].parent)n[i].b=gate(n[i].g,n.data(),n[i].ch);
    }
    Bits sensitive(int id)const{
        Bits c=ones();
        for(int i=id;n[i].parent>=0;i=n[i].parent){
            const auto& p=n[n[i].parent];int j=n[i].pos;
            auto val=[&](int k){return n[p.ch[k]].b;};
            if(p.g==G_NAND2)c=tt_and(c,val(1-j));
            else if(p.g==G_NAND3)c=tt_and(c,tt_and(val((j+1)%3),val((j+2)%3)));
            else if(p.g==G_NOR2)c=tt_and(c,tt_not(val(1-j)));
            else if(p.g==G_OAI21)c=tt_and(c,j==2?tt_or(val(0),val(1)):tt_and(val(2),tt_not(val(1-j))));
            else if(p.g==G_OAI22)c=tt_and(c,tt_and(tt_not(val(j^1)),tt_or(val(j^2),val(j^3))));
            else std::abort();
        }return c;
    }
    void read_node(istream& in,int id,Random& rng,bool rotate_wires){
        string op;in>>op;
        if(!n[id].arity){
            int sub,f;in>>sub>>f;if(op!="L")std::abort();
            if(rotate_wires){
                array<int,4> wires;
                for(int k=0;k<4;++k)wires[k]=(subsets.v[sub][k]+1)%8;
                int s=0;for(;s<70;++s){bool matches=true;for(int w:wires)if(find(subsets.v[s],subsets.v[s]+4,w)==subsets.v[s]+4)matches=false;if(matches)break;}
                int w=0;for(int x=0;x<256;++x){int local=0;for(int j=0;j<4;++j)local|=((x>>wires[j])&1)<<j;if(f>>local&1)w|=1<<subsets.idx[s][x];}
                f=w;sub=s;
            }
            int k=pool->code(sub,f);
            if(k<0){
                int best=999;auto wanted=subsets.expand(sub,f);
                for(int j=0;j<pool->count;++j){int t=sub*pool->count+j;int h=dist(pool->values[t],wanted);
                    if(h<best || (h==best&&rng.pick(3)==0)){best=h;k=t;}}
            }set(id,k);return;
        }
        int g;in>>g;if(op!="C"||g!=n[id].g)std::abort();
        for(int k=0;k<n[id].arity;++k)read_node(in,n[id].ch[k],rng,rotate_wires);
    }
    void write(ostream& out,int id=0)const{
        if(!n[id].arity){int k=n[id].key;out<<"L "<<k/pool->count<<" "<<lib.byTime[k%pool->count]<<" ";return;}
        out<<"C "<<n[id].g<<" ";for(int j=0;j<n[id].arity;++j)write(out,n[id].ch[j]);
    }
    int propose(int node,Bits target,Random& rng,int& h,int refit_percent=10)const{
        int cnt=pool->count,old=n[node].key;
        auto care=sensitive(node);auto error=tt_xor(n[0].b,target);
        auto with_old=tt_xor(error,tt_and(care,n[node].b));
        auto score=[&](int k){return tt_pop(tt_xor(with_old,tt_and(care,pool->values[k])));};
        int choice=old,mode=rng.pick(100);
        if(mode<refit_percent){
            h=score(old);
            for(int a=0;a<3;++a){
                int base=(a==0?old/cnt:rng.pick(70))*cnt;
                int start=rng.pick(cnt);
                for(int j=0;j<cnt;++j){
                    int k=base+(start+j>=cnt?start+j-cnt:start+j),cost=score(k);
                    if(cost<h){choice=k;h=cost;}
                }
            }
        }else{
            int roll=rng.pick(100);
            if(roll<38){int word=lib.byTime[old%cnt];int k=-1;
                for(int a=0;a<10&&k<0;++a){int w=word^(1<<rng.pick(16));if(rng.pick(4)==0)w^=1<<rng.pick(16);k=pool->code(old/cnt,w);}
                choice=k<0?old/cnt*cnt+rng.pick(cnt):k;
            }else if(roll<61)choice=(old/cnt)*cnt+rng.pick(cnt);
            else if(roll<93)choice=rng.pick(70)*cnt+old%cnt;
            else choice=rng.pick(pool->values.size());
            h=score(choice);
        }
        return choice;
    }
};
inline int leftover(int t,const string& shape){for(char g:shape)t-=GDELAY[g-'0'];return t;}
inline Bits tt_string(const string& s){
    Bits t{};if(s.size()!=256)std::abort();for(int i=0;i<256;++i)if(s[i]=='1')t.w[i/64]|=1ull<<(i%64);return t;
}
