// Variable-structure formula search under an exact latency budget.
// A formula is a tree of cells (Table I) whose leaves are 4-variable
// components from the exact library R4(b) applied to any 4 of the 8 inputs,
// where b is the leaf's remaining budget (T minus the delays above it).
// By construction, the latency of every formula is <= T under M1-M5.
//
// Modes:
//   nl   : one balanced 8-var function, maximize nonlinearity
//   rssb : f generates a rotation-symmetric S-box S(x)_i = f(rotr(x,i));
//          bijective, minimize DU / maximize NL
//   fit  : synthesize a given 8-var target function (Hamming distance 0)
#include "common.h"
#include <chrono>

Lib4 LIB; Subsets SUB;
int TBUD;                       // latency budget (0.001 ps)
vector<int> CELLS;              // allowed internal cells
mt19937_64 rng;
inline double urand(){ return (rng()>>11)*(1.0/9007199254740992.0); }
inline int irand(int n){ return int(rng()%uint64_t(n)); }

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
    Node& x=T.n[id]; x.g=G_LEAF; x.nch=0; x.sub=irand(70); x.f=randleaf(x.bud); x.val=leafval(x.sub,x.f);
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
bool mutate(Tree& T){
    vector<int> ids,pars; collect(T,T.root,-1,ids,pars);
    int k=irand(ids.size()); int id=ids[k];
    Node& x=T.n[id];
    double r=urand();
    if(x.g==G_LEAF){
        if(r<0.45){ // local: flip bits of f while staying in library
            uint16_t f=x.f; bool ok=false;
            for(int t=0;t<30;t++){ uint16_t g=f^(1u<<irand(16)); if(urand()<0.3) g^=(1u<<irand(16));
                if(LIB.rec[g].t<=x.bud){ x.f=g; ok=true; break; } }
            if(!ok) x.f=randleaf(x.bud);
        } else if(r<0.65){ x.f=randleaf(x.bud); }
        else if(r<0.85){ x.sub=irand(70); }
        else { vector<int> cs=cellsFor(x.bud); if(cs.empty()||(int)ids.size()>=MAXNODES){ x.f=randleaf(x.bud);} else { makeCell(T,id,cs[irand(cs.size())],3); } }
        if(T.n[id].g==G_LEAF) T.n[id].val=leafval(T.n[id].sub,T.n[id].f);
    } else {
        if(r<0.15 && x.bud<=LEAFSAT){ x.g=G_LEAF; x.nch=0; x.sub=irand(70); x.f=randleaf(x.bud); x.val=leafval(x.sub,x.f); }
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

// ---------- costs ----------
string MODE;
TT TARGET;
int XW=64;     // Walsh threshold for spectral cost
int YD=8;      // DDT threshold
double WB=1.0; double COLLW=3000.0;

struct Score { double cost; int nl; int du; int bal; int coll; };

// single function: Walsh spectrum
Score scoreNL(const TT& f){
    int a[256]; for(int x=0;x<256;x++) a[x]=tt_get(f,x)?-1:1; fwht(a);
    double c=0; int mx=0;
    for(int w=1;w<256;w++){ int v=abs(a[w]); mx=max(mx,v); if(v>XW-16) { double d=v-(XW-16); c+=d*d*d; } }
    Score s; s.bal=abs(a[0]); s.cost=c+ 400.0*s.bal*s.bal; s.nl=128-mx/2; s.du=0; s.coll=0; return s;
}

// rotation-symmetric S-box from f
int ORB_REP[256]; vector<int> REPS;   // nonzero orbit representatives
void initOrbits(){
    for(int x=0;x<256;x++){ int m=x; for(int k=1;k<8;k++) m=min(m,rotl8(x,k)); ORB_REP[x]=m; }
    for(int x=1;x<256;x++) if(ORB_REP[x]==x) REPS.push_back(x);
}
void buildS(const TT& f,uint8_t* S){
    uint8_t fb[256]; for(int x=0;x<256;x++) fb[x]=tt_get(f,x);
    for(int x=0;x<256;x++){ int y=0; for(int i=0;i<8;i++) y|=fb[rotr8(x,i)]<<i; S[x]=y; }
}
Score scoreRSSB(const TT& f,bool full=false){
    uint8_t S[256]; buildS(f,S);
    int cnt[256]={0}; for(int x=0;x<256;x++) cnt[S[x]]++;
    int coll=0; for(int v=0;v<256;v++) coll+=cnt[v]*(cnt[v]-1)/2;
    // spectral cost on orbit-representative components
    double c=0; int mxw=0; int a[256];
    for(int u: REPS){
        for(int x=0;x<256;x++) a[x]=(__builtin_popcount(u&S[x])&1)?-1:1;
        fwht(a);
        for(int w=0;w<256;w++){ int v=abs(a[w]); if(w==0){ c+=4.0*v*v; continue;} mxw=max(mxw,v); if(v>XW-16){ double d=v-(XW-16); c+=d*d*d; } }
    }
    // differential cost on orbit-representative input differences
    int mxd=0; int ct[256];
    for(int d: REPS){
        memset(ct,0,sizeof ct); for(int x=0;x<256;x++) ct[S[x]^S[x^d]]++;
        for(int b=1;b<256;b++){ mxd=max(mxd,ct[b]); if(ct[b]>YD-4){ double e=ct[b]-(YD-4); c+=WB*60.0*e*e*e; } }
        if(ct[0]) c+=WB*60.0*ct[0]*ct[0];
    }
    Score s; s.coll=coll; s.nl=128-mxw/2; s.du=mxd; s.bal=0;
    s.cost=c+ COLLW*coll;
    return s;
}
Score scoreFit(const TT& f){
    Score s; TT d=tt_xor(f,TARGET); s.coll=tt_pop(d); s.cost=s.coll; s.nl=0; s.du=0; s.bal=0; return s;
}
Score scoreBij(const TT& f){
    uint8_t S[256]; buildS(f,S);
    int cnt[256]={0}; for(int x=0;x<256;x++) cnt[S[x]]++;
    int coll=0; for(int v=0;v<256;v++) coll+=cnt[v]*(cnt[v]-1)/2;
    Score s; s.coll=coll; s.cost=coll; s.nl=0; s.du=0; s.bal=0; return s;
}
Score score(const TT& f){
    if(MODE=="nl") return scoreNL(f);
    if(MODE=="bij") return scoreBij(f);
    if(MODE=="rssb") return scoreRSSB(f);
    return scoreFit(f);
}

void printTree(const Tree& T,int id,int ind,FILE* o){
    const Node& x=T.n[id];
    for(int i=0;i<ind;i++) fputs("  ",o);
    if(x.g==G_LEAF){ fprintf(o,"LEAF b=%.3f sub=(%d,%d,%d,%d) f=0x%04X t=%.3f\n",x.bud/1000.0,SUB.v[x.sub][0],SUB.v[x.sub][1],SUB.v[x.sub][2],SUB.v[x.sub][3],x.f,LIB.rec[x.f].t/1000.0); }
    else { fprintf(o,"%s b=%.3f\n",GNAME[x.g],x.bud/1000.0); for(int i=0;i<x.nch;i++) printTree(T,x.ch[i],ind+1,o); }
}
// serialize: preorder tokens
void serial(const Tree& T,int id,FILE* o){
    const Node& x=T.n[id];
    if(x.g==G_LEAF) fprintf(o,"L %d %d ",x.sub,x.f);
    else { fprintf(o,"C %d ",x.g); for(int i=0;i<x.nch;i++) serial(T,x.ch[i],o); }
}
int deserialRec(Tree& T,FILE* in,int b){
    char c; int id=T.n.size(); T.n.push_back(Node()); T.n[id].bud=b;
    if(fscanf(in," %c",&c)!=1) return -1;
    if(c=='L'){ int s,f; if(fscanf(in,"%d %d",&s,&f)!=2) return -1; T.n[id].g=G_LEAF; T.n[id].nch=0; T.n[id].sub=s; T.n[id].f=f; T.n[id].val=leafval(s,f); }
    else { int g; if(fscanf(in,"%d",&g)!=1) return -1; T.n[id].g=g; T.n[id].nch=GARITY[g];
        for(int i=0;i<GARITY[g];i++){ int ch=deserialRec(T,in,b-GDELAY[g]); T.n[id].ch[i]=ch; } eval(T,id); }
    return id;
}

int main(int argc,char** argv){
    if(argc<7){ fprintf(stderr,"usage: treesa mode lib.bin T_ps cells(e.g. 2,3,4,5,6,7,8) iters seed [restarts] [out] [target-hex-or-init]\n"); return 1; }
    MODE=argv[1];
    if(!LIB.load(argv[2])){ fprintf(stderr,"lib load fail\n"); return 1; }
    TBUD=int(lround(atof(argv[3])*1000));
    { string s=argv[4]; size_t p=0; while(p<s.size()){ size_t q=s.find(',',p); if(q==string::npos) q=s.size(); CELLS.push_back(atoi(s.substr(p,q-p).c_str())); p=q+1; } }
    long iters=atol(argv[5]); rng.seed(atoll(argv[6]));
    int restarts= argc>7? atoi(argv[7]):1;
    string out= argc>8? argv[8]: "";
    const char* extra = argc>9? argv[9]: nullptr;
    if(getenv("XW")) XW=atoi(getenv("XW"));
    if(getenv("YD")) YD=atoi(getenv("YD"));
    if(getenv("WB")) WB=atof(getenv("WB")); if(getenv("COLLW")) COLLW=atof(getenv("COLLW"));
    if(getenv("PEXP")) PEXP=atof(getenv("PEXP"));
    if(getenv("MAXN")) MAXNODES=atoi(getenv("MAXN"));
    initOrbits();
    if(MODE=="fit"){ // target as 64 hex chars, bit x = f(x), most significant word first
        string h=extra; for(int i=0;i<4;i++) TARGET.w[3-i]=strtoull(h.substr(i*16,16).c_str(),nullptr,16);
    }
    double temp0= getenv("T0")? atof(getenv("T0")) : ((MODE=="fit"||MODE=="bij")? 2.0 : 2000.0);
    Score globalBest; globalBest.cost=1e300; Tree globalT;
    for(int rs=0; rs<restarts; rs++){
        Tree T; T.root=newnode(T,TBUD,0); evalAll(T,T.root);
        if(MODE=="rssb" && extra){ FILE* in=fopen(extra,"r"); if(in){ Tree U; int r=deserialRec(U,in,TBUD); fclose(in); if(r==0){ T=U; T.root=0; evalAll(T,0);} } }
        Score cur=score(T.n[T.root].val); Tree best=T; Score bs=cur;
        for(long it=0; it<iters; it++){
            double temp=temp0*pow(1e-4, double(it)/iters);
            Tree save=T;
            mutate(T);
            if((int)T.n.size()>4*MAXNODES) T=compact(T);
            Score s=score(T.n[T.root].val);
            double dc=s.cost-cur.cost;
            if(dc<=0 || urand()<exp(-dc/temp)){ cur=s; if(s.cost<bs.cost){ bs=s; best=T; } }
            else T=save;
            if((it&0x3FFFF)==0 && getenv("VERB")) fprintf(stderr,"  it=%ld cost=%.1f nl=%d du=%d coll=%d bal=%d\n",it,cur.cost,cur.nl,cur.du,cur.coll,cur.bal);
        }
        best=compact(best);
        fprintf(stderr,"restart %d: cost=%.1f nl=%d du=%d coll=%d bal=%d nodes=%d\n",rs,bs.cost,bs.nl,bs.du,bs.coll,bs.bal,countNodes(best,0));
        if(bs.cost<globalBest.cost){ globalBest=bs; globalT=best; }
    }
    printf("BEST cost=%.1f nl=%d du=%d coll=%d bal=%d\n",globalBest.cost,globalBest.nl,globalBest.du,globalBest.coll,globalBest.bal);
    if(!out.empty()){ FILE* o=fopen(out.c_str(),"w"); serial(globalT,0,o); fprintf(o,"\n"); fclose(o);
        string o2=out+".txt"; FILE* p=fopen(o2.c_str(),"w"); printTree(globalT,0,0,p);
        TT v=globalT.n[0].val; fprintf(p,"TT=%016llx%016llx%016llx%016llx\n",(unsigned long long)v.w[3],(unsigned long long)v.w[2],(unsigned long long)v.w[1],(unsigned long long)v.w[0]); fclose(p); }
    return 0;
}
