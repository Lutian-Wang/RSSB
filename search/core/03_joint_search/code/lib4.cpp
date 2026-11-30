// Exact time-indexed library of 4-variable Boolean functions under the
// constant-delay model M1-M5 of the paper (NanGate 45 nm, Table I).
// Label-setting (Dijkstra) over real functions, with "virtual" unions a|b and
// products a&b so that 3/4-input cells cost O(N^2) instead of O(N^3).
// Times are integers in units of 0.001 ps.
//
// usage: lib4 <cellset: L | LN | FULL> <constants: 0|1> <out.bin>
//   L    = {INV,NAND2,OAI21,NAND3,NAND4,OAI22}            (paper's set)
//   LN   = L + NOR2
//   FULL = L + NOR2 + AND2 + XNOR2 + XOR2                 (all of Table I)
// output: for each of 65536 functions: int32 time (INF if unreachable),
//         uint8 gate, uint16 a, uint16 b, uint16 c, uint16 d   (recipe)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <queue>
#include <string>
using namespace std;

enum Gate : uint8_t { G_IN=0, G_CONST, G_INV, G_NAND2, G_NAND3, G_NAND4, G_OAI21, G_OAI22,
                      G_NOR2, G_AND2, G_XNOR2, G_XOR2 };
static const int D_INV=22048, D_NAND2=27886, D_OAI21=32651, D_NAND3=34767, D_NAND4=44487,
                 D_OAI22=54596, D_AND2=40171, D_NOR2=40650, D_XNOR2=57604, D_XOR2=73019;
static const int INF = 0x3fffffff;

int T[65536];               // best arrival of real function
uint8_t RG[65536];          // recipe gate
uint16_t RA[65536], RB[65536], RC[65536], RD[65536];
bool fin[65536];
int TU[65536], TP[65536];   // virtual union / product times
uint16_t UA[65536], UB[65536], PA[65536], PB[65536];

typedef pair<int,int> PI;
priority_queue<PI, vector<PI>, greater<PI>> pq;

inline void relax(uint16_t h, int t, uint8_t g, uint16_t a, uint16_t b=0, uint16_t c=0, uint16_t d=0){
    if (t < T[h]) { T[h]=t; RG[h]=g; RA[h]=a; RB[h]=b; RC[h]=c; RD[h]=d; pq.push({t,h}); }
}

int main(int argc, char** argv){
    if (argc<4){ fprintf(stderr,"usage\n"); return 1; }
    string cs=argv[1]; bool consts=atoi(argv[2]);
    bool useNOR = (cs=="LN"||cs=="FULL"), useFULL=(cs=="FULL");
    for(int i=0;i<65536;i++){T[i]=INF;TU[i]=INF;TP[i]=INF;fin[i]=false;}
    const uint16_t X[4]={0xAAAA,0xCCCC,0xF0F0,0xFF00};
    for(int i=0;i<4;i++) relax(X[i],0,G_IN,i);
    if(consts){ relax(0x0000,0,G_CONST,0); relax(0xFFFF,0,G_CONST,1); }
    vector<uint16_t> R, UL, PL;  // finalized real, union, product
    R.reserve(65536); UL.reserve(65536); PL.reserve(65536);
    while(!pq.empty()){
        auto [t,f]=pq.top(); pq.pop();
        if (fin[f] || t!=T[f]) continue;
        fin[f]=true; R.push_back(f);
        // INV
        relax(~f & 0xFFFF, t+D_INV, G_INV, f);
        // f as the single 'c' input against existing virtual entries
        for(uint16_t u: UL){ relax(~(u&f)&0xFFFF, t+D_OAI21, G_OAI21, UA[u],UB[u],f); }
        for(uint16_t p: PL){ relax(~(p&f)&0xFFFF, t+D_NAND3, G_NAND3, PA[p],PB[p],f); }
        // new pairs (f,g), g finalized (including f itself)
        size_t nR=R.size();
        for(size_t k=0;k<nR;k++){
            uint16_t g=R[k];
            if(useFULL){
                uint16_t x=f^g;
                relax(~x&0xFFFF, t+D_XNOR2, G_XNOR2, f,g);
                relax(x, t+D_XOR2, G_XOR2, f,g);
            }
            uint16_t u=f|g;
            if(TU[u]==INF){
                TU[u]=t; UA[u]=f; UB[u]=g; UL.push_back(u);
                if(useNOR) relax(~u&0xFFFF, t+D_NOR2, G_NOR2, f,g);
                for(uint16_t c: R) relax(~(u&c)&0xFFFF, t+D_OAI21, G_OAI21, f,g,c);
                for(uint16_t u2: UL) relax(~(u&u2)&0xFFFF, t+D_OAI22, G_OAI22, f,g,UA[u2],UB[u2]);
            }
            uint16_t p=f&g;
            if(TP[p]==INF){
                TP[p]=t; PA[p]=f; PB[p]=g; PL.push_back(p);
                relax(~p&0xFFFF, t+D_NAND2, G_NAND2, f,g);
                if(useFULL) relax(p, t+D_AND2, G_AND2, f,g);
                for(uint16_t c: R) relax(~(p&c)&0xFFFF, t+D_NAND3, G_NAND3, f,g,c);
                for(uint16_t p2: PL) relax(~(p&p2)&0xFFFF, t+D_NAND4, G_NAND4, f,g,PA[p2],PB[p2]);
            }
        }
    }
    FILE* fo=fopen(argv[3],"wb");
    for(int h=0;h<65536;h++){
        fwrite(&T[h],4,1,fo); fwrite(&RG[h],1,1,fo);
        fwrite(&RA[h],2,1,fo); fwrite(&RB[h],2,1,fo); fwrite(&RC[h],2,1,fo); fwrite(&RD[h],2,1,fo);
    }
    fclose(fo);
    int mx=0, mxf=0, unreach=0;
    for(int h=0;h<65536;h++){ if(T[h]==INF){unreach++;continue;} if(T[h]>mx){mx=T[h];mxf=h;} }
    printf("cellset=%s consts=%d  reachable=%d unreachable=%d  max=%.3f ps at 0x%04X\n",
           cs.c_str(), consts, 65536-unreach, unreach, mx/1000.0, mxf);
    return 0;
}
