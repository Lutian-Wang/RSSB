// Shared helpers: delay constants, 4-var library loading, 8-var truth tables.
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <cmath>
using namespace std;

enum Gate : uint8_t { G_IN=0, G_CONST, G_INV, G_NAND2, G_NAND3, G_NAND4, G_OAI21, G_OAI22,
                      G_NOR2, G_AND2, G_XNOR2, G_XOR2, G_LEAF=100 };
static const char* GNAME[] = {"IN","CONST","INV","NAND2","NAND3","NAND4","OAI21","OAI22","NOR2","AND2","XNOR2","XOR2"};
static const int GDELAY[] = {0,0,22048,27886,34767,44487,32651,54596,40650,40171,57604,73019};
static const int GARITY[] = {0,0,1,2,3,4,3,4,2,2,2,2};

#pragma pack(push,1)
struct LibRec { int32_t t; uint8_t g; uint16_t a,b,c,d; };
#pragma pack(pop)

struct Lib4 {
    LibRec rec[65536];
    vector<uint16_t> byTime;   // functions sorted by arrival time
    vector<int> sortedT;
    bool load(const char* path){
        FILE* f=fopen(path,"rb"); if(!f) return false;
        size_t n=fread(rec,sizeof(LibRec),65536,f); fclose(f);
        if(n!=65536) return false;
        byTime.resize(65536); for(int i=0;i<65536;i++) byTime[i]=i;
        sort(byTime.begin(),byTime.end(),[&](uint16_t a,uint16_t b){return rec[a].t<rec[b].t;});
        sortedT.resize(65536); for(int i=0;i<65536;i++) sortedT[i]=rec[byTime[i]].t;
        return true;
    }
    // number of functions with arrival <= b
    int count(int b) const { return int(upper_bound(sortedT.begin(),sortedT.end(),b)-sortedT.begin()); }
};

// 256-bit truth table of an 8-variable function; bit x = f(x)
struct TT { uint64_t w[4]; };
inline TT tt_and(const TT&a,const TT&b){TT r; for(int i=0;i<4;i++) r.w[i]=a.w[i]&b.w[i]; return r;}
inline TT tt_or (const TT&a,const TT&b){TT r; for(int i=0;i<4;i++) r.w[i]=a.w[i]|b.w[i]; return r;}
inline TT tt_xor(const TT&a,const TT&b){TT r; for(int i=0;i<4;i++) r.w[i]=a.w[i]^b.w[i]; return r;}
inline TT tt_not(const TT&a){TT r; for(int i=0;i<4;i++) r.w[i]=~a.w[i]; return r;}
inline bool tt_get(const TT&a,int x){ return (a.w[x>>6]>>(x&63))&1; }
inline int tt_pop(const TT&a){ int s=0; for(int i=0;i<4;i++) s+=__builtin_popcountll(a.w[i]); return s; }

// 70 four-element subsets of {0..7}
struct Subsets {
    int n=0; int v[70][4]; uint8_t idx[70][256];
    // for each subset s and 4-var function f: expanded table cached on demand
    Subsets(){
        for(int a=0;a<8;a++)for(int b=a+1;b<8;b++)for(int c=b+1;c<8;c++)for(int d=c+1;d<8;d++){
            v[n][0]=a;v[n][1]=b;v[n][2]=c;v[n][3]=d;
            for(int x=0;x<256;x++) idx[n][x]=((x>>a)&1)|(((x>>b)&1)<<1)|(((x>>c)&1)<<2)|(((x>>d)&1)<<3);
            n++;
        }
    }
    TT expand(int s, uint16_t f) const {
        TT r={{0,0,0,0}};
        for(int x=0;x<256;x++) if((f>>idx[s][x])&1) r.w[x>>6]|=1ull<<(x&63);
        return r;
    }
};

inline int rotr8(int x,int k){ k&=7; return ((x>>k)|(x<<(8-k)))&0xFF; }
inline int rotl8(int x,int k){ k&=7; return ((x<<k)|(x>>(8-k)))&0xFF; }

// Walsh transform of a +-1 vector (in place), length 256
inline void fwht(int* a){
    for(int h=1;h<256;h<<=1) for(int i=0;i<256;i+=h<<1) for(int j=i;j<i+h;j++){
        int x=a[j],y=a[j+h]; a[j]=x+y; a[j+h]=x-y; }
}

// Full S-box metrics
struct Metrics { int du; int nl; int maxw; int deg; int lu; };
inline int sbox_du(const uint8_t* S){
    int mx=0; int cnt[256];
    for(int a=1;a<256;a++){ memset(cnt,0,sizeof cnt);
        for(int x=0;x<256;x++) cnt[S[x]^S[x^a]]++;
        for(int b=0;b<256;b++) if(cnt[b]>mx) mx=cnt[b]; }
    return mx;
}
inline int sbox_maxw(const uint8_t* S){
    int mx=0; int a[256];
    for(int u=1;u<256;u++){
        for(int x=0;x<256;x++) a[x]= (__builtin_popcount(u&S[x])&1)? -1:1;
        fwht(a);
        for(int w=0;w<256;w++){ int v=abs(a[w]); if(v>mx) mx=v; }
    }
    return mx;
}
inline int bool_deg(const TT& f){
    // ANF via Moebius transform
    uint8_t a[256]; for(int x=0;x<256;x++) a[x]=tt_get(f,x);
    for(int i=0;i<8;i++) for(int x=0;x<256;x++) if(x>>i&1) a[x]^=a[x^(1<<i)];
    int d=0; for(int x=0;x<256;x++) if(a[x]) d=max(d,__builtin_popcount(x));
    return d;
}
inline int sbox_mindeg(const uint8_t* S){
    int md=99;
    for(int u=1;u<256;u++){ TT f={{0,0,0,0}};
        for(int x=0;x<256;x++) if(__builtin_popcount(u&S[x])&1) f.w[x>>6]|=1ull<<(x&63);
        md=min(md,bool_deg(f)); }
    return md;
}
