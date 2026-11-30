#pragma once
#include "common.h"
Lib4 LIB; Subsets SUB;
vector<int> ALLOWSUB; // allowed leaf subsets (empty = all 70)
int TBUD;                       // latency budget (0.001 ps)
vector<int> CELLS;              // allowed internal cells
mt19937_64 rng;
inline double urand(){ return (rng()>>11)*(1.0/9007199254740992.0); }
inline int irand(int n){ return int(rng()%uint64_t(n)); }
inline int randsub(){ return ALLOWSUB.empty()? (int)(rng()%70) : ALLOWSUB[rng()%ALLOWSUB.size()]; }


struct Node { uint8_t g; int bud; int nch; int ch[4]; int sub; uint16_t f; TT val; };
struct Tree {
    vector<Node> n; int root=0;
};
int MAXNODES=400;
double PEXP=0.35;               // probability to expand a node into a cell when optional
int LEAFSAT=121074;             // budgets above this are wasted on a leaf

TT leafval(int sub,uint16_t f){ return SUB.expand(sub,f); }
uint16_t randleaf(int b){ int c=LIB.count(b); return LIB.byTime[irand(c)]; }

int newnode(Tree& T,int b,int depth);
void mkleaf(Tree& T,int id){
    Node& x=T.n[id]; x.g=G_LEAF; x.nch=0; x.sub=randsub(); x.f=randleaf(x.bud); x.val=leafval(x.sub,x.f);
}
void eval(Tree& T,int id){
    Node& x=T.n[id];
    if(x.g==G_LEAF){ return; }
    TT a[4]; for(int i=0;i<x.nch;i++) a[i]=T.n[x.ch[i]].val;
    TT r;
    switch(x.g){
        case G_INV: r=tt_not(a[0]); break;
        case G_NAND2: r=tt_not(tt_and(a[0],a[1])); break;
        case G_NAND3: r=tt_not(tt_and(tt_and(a[0],a[1]),a[2])); break;
        case G_NAND4: r=tt_not(tt_and(tt_and(a[0],a[1]),tt_and(a[2],a[3]))); break;
        case G_OAI21: r=tt_not(tt_and(tt_or(a[0],a[1]),a[2])); break;
        case G_OAI22: r=tt_not(tt_and(tt_or(a[0],a[1]),tt_or(a[2],a[3]))); break;
        case G_NOR2: r=tt_not(tt_or(a[0],a[1])); break;
        case G_AND2: r=tt_and(a[0],a[1]); break;
        case G_XNOR2: r=tt_not(tt_xor(a[0],a[1])); break;
        case G_XOR2: r=tt_xor(a[0],a[1]); break;
        default: r=a[0];
    }
    T.n[id].val=r;
}
void evalAll(Tree& T,int id){
    Node& x=T.n[id]; for(int i=0;i<x.nch;i++) evalAll(T,x.ch[i]); eval(T,id);
}
int countNodes(const Tree& T,int id){ int s=1; for(int i=0;i<T.n[id].nch;i++) s+=countNodes(T,T.n[id].ch[i]); return s; }

vector<int> cellsFor(int b){ vector<int> r; for(int g:CELLS) if(GDELAY[g]<=b) r.push_back(g); return r; }

void makeCell(Tree& T,int id,int g,int depth){
    T.n[id].g=g; T.n[id].nch=GARITY[g];
    int cb=T.n[id].bud-GDELAY[g];
    for(int i=0;i<GARITY[g];i++){ int c=newnode(T,cb,depth+1); T.n[id].ch[i]=c; }
    eval(T,id);
}
int newnode(Tree& T,int b,int depth){
    int id=T.n.size(); T.n.push_back(Node()); T.n[id].bud=b; T.n[id].nch=0;
    vector<int> cs=cellsFor(b);
    bool must = b>LEAFSAT;
    if(!cs.empty() && (must || (urand()<PEXP && depth<10 && (int)T.n.size()<MAXNODES))){
        makeCell(T,id,cs[irand(cs.size())],depth);
    } else mkleaf(T,id);
    return id;
}
// rebuild tree compactly (garbage-collect unreachable nodes)
void compactRec(const Tree& A,int id,Tree& B){
    int nid=B.n.size(); B.n.push_back(A.n[id]);
    for(int i=0;i<A.n[id].nch;i++){ int c=B.n.size(); compactRec(A,A.n[id].ch[i],B); B.n[nid].ch[i]=c; }
}
Tree compact(const Tree& A){ Tree B; B.n.reserve(A.n.size()); compactRec(A,A.root,B); B.root=0; return B; }

// collect node ids and parents
void collect(const Tree& T,int id,int par,vector<int>& ids,vector<int>& pars){
    ids.push_back(id); pars.push_back(par);
    for(int i=0;i<T.n[id].nch;i++) collect(T,T.n[id].ch[i],id,ids,pars);
}
// re-evaluate path to root
void reevalPath(Tree& T,int id,const vector<int>& par,const vector<int>& ids){
    // build map id->parent
    int cur=id;
    while(cur!=-1){ eval(T,cur); int p=-1; for(size_t k=0;k<ids.size();k++) if(ids[k]==cur){p=par[k];break;} cur=p; }
}

// One random mutation. Returns false if nothing done.
bool FIXED=false;
bool mutate(Tree& T){
    vector<int> ids,pars; collect(T,T.root,-1,ids,pars);
    int k=irand(ids.size()); int id=ids[k];
    if(FIXED){ int tries=0; while(T.n[id].g!=G_LEAF && tries<1000){ k=irand(ids.size()); id=ids[k]; tries++; } }
    Node& x=T.n[id];
    double r=urand();
    if(x.g==G_LEAF){
        if(r<0.45){ // local: flip bits of f while staying in library
            uint16_t f=x.f; bool ok=false;
            for(int t=0;t<30;t++){ uint16_t g=f^(1u<<irand(16)); if(urand()<0.3) g^=(1u<<irand(16));
                if(LIB.rec[g].t<=x.bud){ x.f=g; ok=true; break; } }
            if(!ok) x.f=randleaf(x.bud);
        } else if(r<0.65){ x.f=randleaf(x.bud); }
        else if(r<0.85 || FIXED){ x.sub=randsub(); }
        else { vector<int> cs=cellsFor(x.bud); if(cs.empty()||(int)ids.size()>=MAXNODES){ x.f=randleaf(x.bud);} else { makeCell(T,id,cs[irand(cs.size())],3); } }
        if(T.n[id].g==G_LEAF) T.n[id].val=leafval(T.n[id].sub,T.n[id].f);
    } else {
        if(r<0.15 && x.bud<=LEAFSAT){ x.g=G_LEAF; x.nch=0; x.sub=randsub(); x.f=randleaf(x.bud); x.val=leafval(x.sub,x.f); }
        else if(r<0.35){ // change cell type, keep / regrow children
            vector<int> cs=cellsFor(x.bud); int g=cs[irand(cs.size())];
            if(GDELAY[g]==GDELAY[x.g] && GARITY[g]==GARITY[x.g]){ x.g=g; }
            else { int old[4]; int on=x.nch; for(int i=0;i<on;i++) old[i]=x.ch[i];
                T.n[id].g=g; T.n[id].nch=GARITY[g]; int cb=T.n[id].bud-GDELAY[g];
                for(int i=0;i<GARITY[g];i++){
                    if(i<on && T.n[old[i]].bud==cb) T.n[id].ch[i]=old[i];
                    else { int c=newnode(T,cb,3); T.n[id].ch[i]=c; }
                }
            }
            eval(T,id);
        } else if(r<0.5){ // swap two children
            if(x.nch>=2){ int a=irand(x.nch), b=irand(x.nch); swap(x.ch[a],x.ch[b]); }
            eval(T,id);
        } else return mutate(T);
    }
    // re-evaluate ancestors
    int cur=pars[k];
    while(cur!=-1){ eval(T,cur); int p=-1; for(size_t q=0;q<ids.size();q++) if(ids[q]==cur){p=pars[q];break;} cur=p; }
    return true;
}


// shape grammar: L | GATE(child,child,...)   e.g. NAND2(OAI21(L,L,L),L)
int gateByName(const string& s){ for(int g=2;g<12;g++) if(s==GNAME[g]) return g; return -1; }
int parseShape(Tree& T,const string& s,size_t& p,int b){
    int id=T.n.size(); T.n.push_back(Node()); T.n[id].bud=b; T.n[id].nch=0;
    if(s[p]=='L'){ p++; if(b<0){fprintf(stderr,"negative leaf budget\n"); exit(1);} mkleaf(T,id); return id; }
    size_t q=s.find('(',p); string nm=s.substr(p,q-p); int g=gateByName(nm); if(g<0){fprintf(stderr,"bad gate %s\n",nm.c_str()); exit(1);}
    p=q+1; T.n[id].g=g; T.n[id].nch=GARITY[g];
    for(int i=0;i<GARITY[g];i++){ int c=parseShape(T,s,p,b-GDELAY[g]); T.n[id].ch[i]=c; if(s[p]==',') p++; }
    if(s[p]!=')'){fprintf(stderr,"parse error at %zu\n",p); exit(1);} p++;
    eval(T,id); return id;
}
Tree shapeTree(const string& s,int b){ Tree T; size_t p=0; T.root=parseShape(T,s,p,b); return T; }

// Exact single-leaf re-fit: choose the leaf function (and optionally subset) that
// minimises the Hamming distance between the formula output and `target`,
// given the rest of the formula fixed. Returns true if the leaf was changed.
static TT forcedRoot(Tree& T,const vector<int>& ids,const vector<int>& pars,int k,const TT& v){
    // evaluate path from leaf ids[k] to root with leaf value v, without modifying T
    int id=ids[k]; TT cur=v; int child=id; int p=pars[k];
    while(p!=-1){
        Node& x=T.n[p]; TT a[4]; for(int i=0;i<x.nch;i++) a[i]= (x.ch[i]==child)? cur : T.n[x.ch[i]].val;
        TT r;
        switch(x.g){
            case G_INV: r=tt_not(a[0]); break;
            case G_NAND2: r=tt_not(tt_and(a[0],a[1])); break;
            case G_NAND3: r=tt_not(tt_and(tt_and(a[0],a[1]),a[2])); break;
            case G_NAND4: r=tt_not(tt_and(tt_and(a[0],a[1]),tt_and(a[2],a[3]))); break;
            case G_OAI21: r=tt_not(tt_and(tt_or(a[0],a[1]),a[2])); break;
            case G_OAI22: r=tt_not(tt_and(tt_or(a[0],a[1]),tt_or(a[2],a[3]))); break;
            case G_NOR2: r=tt_not(tt_or(a[0],a[1])); break;
            case G_AND2: r=tt_and(a[0],a[1]); break;
            case G_XNOR2: r=tt_not(tt_xor(a[0],a[1])); break;
            case G_XOR2: r=tt_xor(a[0],a[1]); break;
            default: r=a[0];
        }
        cur=r; child=p; int q=-1; for(size_t j=0;j<ids.size();j++) if(ids[j]==p){ q=pars[j]; break; } p=q;
    }
    return cur;
}
int NSUBTRY=2;
bool refitLeaf(Tree& T,const TT& target){
    vector<int> ids,pars; collect(T,T.root,-1,ids,pars);
    vector<int> leaves; for(size_t k=0;k<ids.size();k++) if(T.n[ids[k]].g==G_LEAF) leaves.push_back(k);
    if(leaves.empty()) return false;
    int k=leaves[irand(leaves.size())]; int id=ids[k];
    TT z={{0,0,0,0}}, o={{~0ull,~0ull,~0ull,~0ull}};
    TT r0=forcedRoot(T,ids,pars,k,z), r1=forcedRoot(T,ids,pars,k,o);
    TT c0=tt_xor(r0,target), c1=tt_xor(r1,target);   // 1 = mismatch if leaf takes that value
    int bud=T.n[id].bud; int cnt=LIB.count(bud);
    int bestSub=T.n[id].sub; uint16_t bestF=T.n[id].f; long bestCost=1<<30;
    for(int tr=0; tr<=NSUBTRY; tr++){
        int s = tr==0? T.n[id].sub : randsub();
        int C0[16]={0}, Dd[16]={0}; long base=0;
        for(int x=0;x<256;x++){ int p=SUB.idx[s][x]; int a=tt_get(c0,x), b=tt_get(c1,x); C0[p]+=a; Dd[p]+=b-a; }
        for(int p=0;p<16;p++) base+=C0[p];
        for(int i=0;i<cnt;i++){ uint16_t f=LIB.byTime[i]; long c=base; uint16_t m=f; while(m){ int p=__builtin_ctz(m); c+=Dd[p]; m&=m-1; }
            if(c<bestCost || (c==bestCost && irand(4)==0)){ bestCost=c; bestF=f; bestSub=s; } }
    }
    bool changed = bestF!=T.n[id].f || bestSub!=T.n[id].sub;
    T.n[id].f=bestF; T.n[id].sub=bestSub; T.n[id].val=leafval(bestSub,bestF);
    int cur=pars[k];
    while(cur!=-1){ eval(T,cur); int p=-1; for(size_t q=0;q<ids.size();q++) if(ids[q]==cur){p=pars[q];break;} cur=p; }
    return changed;
}
