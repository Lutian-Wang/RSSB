// Co-evolution of a rotation-symmetric S-box S (RSSB, S(rotl x) = rotl S(x))
// and a latency-bounded formula C for its generator f(x) = S(x)_0
// (and optionally a formula C' for the generator of S^-1).
// Cost = crypto(S) + lambda * HD(f_S, C) [+ lambda * HD(g_S, C')].
// Every formula meets the latency budget T by construction.
#include "tree.h"

int ORBREP[256]; vector<int> REPS;          // nonzero orbit reps
vector<vector<int>> BYSIZE;                 // orbit reps grouped by orbit size (excluding 0x00, 0xFF)
int orbsize(int x){ for(int k=1;k<=8;k++) if(rotl8(x,k)==x) return k; return 8; }
void initOrbits(){
    for(int x=0;x<256;x++){ int m=x; for(int k=1;k<8;k++) m=min(m,rotl8(x,k)); ORBREP[x]=m; }
    for(int x=1;x<256;x++) if(ORBREP[x]==x) REPS.push_back(x);
    BYSIZE.assign(9,{});
    for(int x=1;x<255;x++) if(ORBREP[x]==x) BYSIZE[orbsize(x)].push_back(x);
}
struct Perm { uint8_t s[256]; int16_t pr[256]; int8_t of[256]; };
bool INVOL=false;
void setOrbit(Perm& P,int a,int img){ for(int k=0;k<8;k++) P.s[rotl8(a,k)]=rotl8(img,k); }
Perm randomRSSB(){
    Perm P; P.s[0]=0; P.s[255]=255; if(irand(2)){ P.s[0]=255; P.s[255]=0; }
    for(int sz: {2,4,8}){ vector<int> v=BYSIZE[sz]; vector<int> w=v; shuffle(w.begin(),w.end(),rng);
        for(size_t i=0;i<v.size();i++) setOrbit(P,v[i],rotl8(w[i],irand(sz))); }
    return P;
}
// ---- involutive RSSB: orbits matched in pairs (or to themselves) ----
vector<vector<int>> ORBS_ALL; // reps by size incl. 0x00 (size 1) and 0xFF (size 1)
void buildInv(Perm& P){
    for(int a=0;a<256;a++){ if(ORBREP[a]!=a) continue; int b=P.pr[a], k=P.of[a];
        if(a==b){ for(int j=0;j<8;j++) P.s[rotl8(a,j)]=rotl8(a,j+k); }
        else if(a<b){ for(int j=0;j<8;j++){ P.s[rotl8(a,j)]=rotl8(b,j+k); P.s[rotl8(b,j)]=rotl8(a,(j-k+8)%8); } } }
}
int sizeOfRep(int a){ return orbsize(a); }
void rematch(Perm& P, vector<int> G){
    shuffle(G.begin(),G.end(),rng); vector<int> left=G;
    while(!left.empty()){ int e=left.back(); left.pop_back(); int sz=sizeOfRep(e);
        if(left.empty() || urand()<0.15){ P.pr[e]=e; P.of[e]= (sz%2==0 && irand(2))? sz/2 : 0; }
        else { int i=irand(left.size()); int f=left[i]; left.erase(left.begin()+i); int k=irand(sz);
            int a=min(e,f), b=max(e,f); P.pr[a]=b; P.pr[b]=a; P.of[a]=k; P.of[b]=(sz-k)%sz; } }
}
Perm randomInv(){
    Perm P; for(int sz: {1,2,4,8}) rematch(P, ORBS_ALL[sz]); buildInv(P); return P;
}
void moveInv(Perm& P){
    double r=urand(); int sz = r<0.9?8:(r<0.97?4:(r<0.99?2:1));
    auto& v=ORBS_ALL[sz]; int u=v[irand(v.size())];
    if(urand()<0.3){ // change offset only
        int b=P.pr[u]; if(b==u){ if(sz%2==0) P.of[u]= P.of[u]? 0: sz/2; }
        else { int k=irand(sz); int a=min(u,b), c=max(u,b); P.of[a]=k; P.of[c]=(sz-k)%sz; }
    } else {
        int w=v[irand(v.size())]; vector<int> G={u}; auto add=[&](int z){ if(find(G.begin(),G.end(),z)==G.end()) G.push_back(z); };
        add(P.pr[u]); add(w); add(P.pr[w]); rematch(P,G);
    }
    buildInv(P);
}
void moveRSSB(Perm& P){
    if(INVOL){ moveInv(P); return; }
    if(urand()<0.5){ // swap images of two orbits of size 8 (or 4)
        int sz = urand()<0.93? 8:4; auto& v=BYSIZE[sz];
        int a=v[irand(v.size())], b=v[irand(v.size())]; if(a==b) return;
        int ia=P.s[a], ib=P.s[b]; setOrbit(P,a,ib); setOrbit(P,b,ia);
    } else { int sz= urand()<0.93?8:4; auto& v=BYSIZE[sz]; int a=v[irand(v.size())]; setOrbit(P,a,rotl8(P.s[a],1+irand(sz-1))); }
}
TT genOf(const Perm& P){ TT f={{0,0,0,0}}; for(int x=0;x<256;x++) if(P.s[x]&1) f.w[x>>6]|=1ull<<(x&63); return f; }
TT genInvOf(const Perm& P){ uint8_t inv[256]; for(int x=0;x<256;x++) inv[P.s[x]]=x; TT f={{0,0,0,0}}; for(int y=0;y<256;y++) if(inv[y]&1) f.w[y>>6]|=1ull<<(y&63); return f; }

int XW=64, YD=8; double FPW= getenv("FPW")?atof(getenv("FPW")):0; int FPMAX= getenv("FPMAX")?atoi(getenv("FPMAX")):0;
struct Crypto { double c; int du; int mw; };
Crypto crypto(const Perm& P){
    Crypto r; r.c=0; r.du=0; r.mw=0; int ct[256]; int a[256];
    for(int d: REPS){ memset(ct,0,sizeof ct); for(int x=0;x<256;x++) ct[P.s[x]^P.s[x^d]]++;
        for(int b=1;b<256;b++){ r.du=max(r.du,ct[b]); if(ct[b]>YD-4){ double e=ct[b]-(YD-4); r.c+=8*e*e*e; } } }
    if(FPW>0){ int fp=0; for(int x=0;x<256;x++) fp+= P.s[x]==x; if(fp>FPMAX) r.c+=FPW*(fp-FPMAX); }
    for(int u: REPS){ for(int x=0;x<256;x++) a[x]=(__builtin_popcount(u&P.s[x])&1)?-1:1; fwht(a);
        for(int w=0;w<256;w++){ int v=abs(a[w]); r.mw=max(r.mw,v); if(v>XW-24){ double e=(v-(XW-24))/4.0; r.c+=e*e*e; } } }
    return r;
}
void serial(const Tree& T,int id,FILE* o){
    const Node& x=T.n[id];
    if(x.g==G_LEAF) fprintf(o,"L %d %d ",x.sub,x.f);
    else { fprintf(o,"C %d ",x.g); for(int i=0;i<x.nch;i++) serial(T,x.ch[i],o); }
}
int main(int argc,char**argv){
    if(argc<8){ fprintf(stderr,"usage: coevo lib T cells iters seed out useInv(0/1)\n"); return 1; }
    LIB.load(argv[1]); TBUD=lround(atof(argv[2])*1000);
    { string s=argv[3]; size_t p=0; while(p<s.size()){ size_t q=s.find(',',p); if(q==string::npos) q=s.size(); CELLS.push_back(atoi(s.substr(p,q-p).c_str())); p=q+1; } }
    long iters=atol(argv[4]); rng.seed(atoll(argv[5])); string out=argv[6]; bool useInv=atoi(argv[7]);
    if(getenv("XW")) XW=atoi(getenv("XW")); if(getenv("YD")) YD=atoi(getenv("YD"));
    if(getenv("PEXP")) PEXP=atof(getenv("PEXP")); if(getenv("MAXN")) MAXNODES=atoi(getenv("MAXN"));
    double L0= getenv("L0")?atof(getenv("L0")):20, L1= getenv("L1")?atof(getenv("L1")):5000;
    double T0= getenv("T0")?atof(getenv("T0")):300, T1= getenv("T1")?atof(getenv("T1")):0.5;
    int CPS= getenv("CPS")?atoi(getenv("CPS")):20;   // circuit moves per S move
    initOrbits();
    ORBS_ALL.assign(9,{}); for(int x=0;x<256;x++) if(ORBREP[x]==x) ORBS_ALL[orbsize(x)].push_back(x);
    INVOL = getenv("INVOL") && atoi(getenv("INVOL"));
    if(getenv("SUBS")){ string s=getenv("SUBS"); size_t p=0; while(p<s.size()){ size_t q=s.find(',',p); if(q==string::npos) q=s.size(); int m=strtol(s.substr(p,q-p).c_str(),nullptr,16); for(int i=0;i<70;i++){ int mm=0; for(int k=0;k<4;k++) mm|=1<<SUB.v[i][k]; if(mm==m) ALLOWSUB.push_back(i);} p=q+1; } fprintf(stderr,"allowed subsets: %zu\n",ALLOWSUB.size()); }
    Perm P= INVOL? randomInv() : randomRSSB(); Crypto cr=crypto(P); TT f=genOf(P), g=genInvOf(P);
    Tree C,D;
    if(getenv("SHAPE")){ FIXED=true; C=shapeTree(getenv("SHAPE"),TBUD); D=shapeTree(getenv("SHAPE"),TBUD); }
    else { C.root=newnode(C,TBUD,0); evalAll(C,0); D.root=newnode(D,TBUD,0); evalAll(D,0); }
    auto hd=[&](const TT& a,const TT& b){ return tt_pop(tt_xor(a,b)); };
    int h1=hd(f,C.n[C.root].val), h2= useInv? hd(g,D.n[D.root].val):0;
    double bestScore=1e300; Perm bestP=P; Tree bestC=C, bestD=D; int bh1=h1,bh2=h2; Crypto bcr=cr;
    double PREFIT= getenv("PREFIT")?atof(getenv("PREFIT")):0.0; if(getenv("NSUB")) NSUBTRY=atoi(getenv("NSUB"));
    double PH= getenv("PH")?atof(getenv("PH")):1.0; bool hinge=false; int XWH= getenv("XWH")?atoi(getenv("XWH")):88, YDH= getenv("YDH")?atoi(getenv("YDH")):12;
    long it=0; long report=iters/40; long nCirc=0; int CHK= getenv("CHK")?atoi(getenv("CHK")):12;
    for(it=0; it<iters; it++){
        double fr=double(it)/iters;
        double lam=L0*pow(L1/L0,fr), temp=T0*pow(T1/T0,fr);
        if(PH<1.0 && fr>=PH && !hinge){ hinge=true; XW=XWH; YD=YDH; cr=crypto(P); }
        double cur=cr.c+lam*(h1+h2);
        int kind = irand(CPS+1);
        if(kind==0){ // S move
            Perm P2=P; moveRSSB(P2); Crypto c2=crypto(P2); TT f2=genOf(P2); int n1=hd(f2,C.n[C.root].val);
            TT g2; int n2=0; if(useInv){ g2=genInvOf(P2); n2=hd(g2,D.n[D.root].val); }
            double nw=c2.c+lam*(n1+n2);
            if(nw<=cur || urand()<exp(-(nw-cur)/temp)){ P=P2; cr=c2; f=f2; h1=n1; if(useInv){g=g2;h2=n2;} }
        } else if(!useInv || urand()<0.5){
            Tree save=C; if(urand()<PREFIT) refitLeaf(C,f); else mutate(C); if((int)C.n.size()>4*MAXNODES) C=compact(C);
            int n1=hd(f,C.n[C.root].val); double nw=cr.c+lam*(n1+h2);
            if(nw<=cur || urand()<exp(-(nw-cur)/temp)){ h1=n1;
                if(n1>0 && n1<=CHK && !useInv){ // does the circuit itself define a bijective RSSB?
                    Perm Q; const TT& hv=C.n[C.root].val; uint8_t fb[256]; for(int x=0;x<256;x++) fb[x]=tt_get(hv,x);
                    bool ok=true; bool seen[256]={0};
                    for(int x=0;x<256&&ok;x++){ int y=0; for(int i=0;i<8;i++) y|=fb[rotr8(x,i)]<<i; if(seen[y]) ok=false; seen[y]=1; Q.s[x]=y; }
                    if(ok && (!INVOL || [&]{ for(int x=0;x<256;x++) if(Q.s[Q.s[x]]!=x) return false; return true; }())){
                        Crypto cq=crypto(Q); if(cq.c<bestScore){ bestScore=cq.c; bestP=Q; bestC=compact(C); bcr=cq; nCirc++; } }
                }
            } else C=save;
        } else {
            Tree save=D; if(urand()<PREFIT) refitLeaf(D,g); else mutate(D); if((int)D.n.size()>4*MAXNODES) D=compact(D);
            int n2=hd(g,D.n[D.root].val); double nw=cr.c+lam*(h1+n2);
            if(nw<=cur || urand()<exp(-(nw-cur)/temp)) h2=n2; else D=save;
        }
        // track best exact solution: HD=0, then crypto
        if(h1==0 && h2==0){ double sc=cr.c; if(sc<bestScore){ bestScore=sc; bestP=P; bestC=compact(C); if(useInv) bestD=compact(D); bh1=0;bh2=0;bcr=cr; } }
        if(report && it%report==0) fprintf(stderr,"it=%ld lam=%.1f T=%.2f crypto=%.0f DU=%d NL=%d hd=%d/%d nodes=%d | best exact: DU=%d NL=%d\n",
            it,lam,temp,cr.c,cr.du,128-cr.mw/2,h1,h2,countNodes(C,0),bestScore<1e300?bcr.du:-1,bestScore<1e300?128-bcr.mw/2:-1);
    }
    // ---- final phase: circuit-only, target = any bijective RSSB meeting the crypto hinge ----
    long FIN= getenv("FIN")? atol(getenv("FIN")) : 0;
    if(FIN>0 && bestScore>=1e300 && !useInv){
        XW=XWH; YD=YDH;
        auto evalH=[&](const Tree& Tr, Perm& Q, int& coll, Crypto& cq){
            const TT& hv=Tr.n[Tr.root].val; uint8_t fb[256]; for(int x=0;x<256;x++) fb[x]=tt_get(hv,x);
            int cnt[256]={0}; for(int x=0;x<256;x++){ int y=0; for(int i=0;i<8;i++) y|=fb[rotr8(x,i)]<<i; Q.s[x]=y; cnt[y]++; }
            coll=0; for(int v=0;v<256;v++) coll+=cnt[v]*(cnt[v]-1)/2;
            if(INVOL){ for(int x=0;x<256;x++) if(Q.s[Q.s[x]]!=x) coll++; }
            cq=crypto(Q); return 2000.0*coll + cq.c; };
        Perm Q; int coll; Crypto cq; double cur=evalH(C,Q,coll,cq);
        fprintf(stderr,"final phase start: coll=%d crypto=%.0f\n",coll,cq.c);
        for(long j=0;j<FIN;j++){
            double temp=50.0*pow(0.01,double(j)/FIN);
            Tree save=C; if(urand()<0.05) refitLeaf(C,genOf(Q)); else mutate(C);
            Perm Q2; int c2; Crypto q2; double nw=evalH(C,Q2,c2,q2);
            if(nw<=cur || urand()<exp(-(nw-cur)/temp)){ cur=nw; Q=Q2; coll=c2; cq=q2;
                if(coll==0 && cq.c<bestScore){ bestScore=cq.c; bestP=Q; bestC=compact(C); bcr=cq; nCirc++; } }
            else C=save;
        }
        fprintf(stderr,"final phase end: coll=%d crypto=%.0f DU=%d NL=%d\n",coll,cq.c,cq.du,128-cq.mw/2);
    }
    if(FIN>0 && bestScore>=1e300 && useInv){
        XW=XWH; YD=YDH;
        auto evalHK=[&](const Tree& A,const Tree& B, Perm& Q, int& coll, int& hk, Crypto& cq){
            const TT& hv=A.n[A.root].val; uint8_t fb[256]; for(int x=0;x<256;x++) fb[x]=tt_get(hv,x);
            int cnt[256]={0}; for(int x=0;x<256;x++){ int y=0; for(int i=0;i<8;i++) y|=fb[rotr8(x,i)]<<i; Q.s[x]=y; cnt[y]++; }
            coll=0; for(int v=0;v<256;v++) coll+=cnt[v]*(cnt[v]-1)/2;
            // inverse generator implied by Q (only meaningful where Q is injective): k(y)=bit0 of Q^-1(y)
            TT want={{0,0,0,0}}; for(int x=0;x<256;x++) if(x&1) want.w[Q.s[x]>>6]|=1ull<<(Q.s[x]&63);
            hk=tt_pop(tt_xor(want,B.n[B.root].val));
            cq=crypto(Q); return 2000.0*coll + 2000.0*hk + cq.c; };
        Perm Q; int coll,hk; Crypto cq; double cur=evalHK(C,D,Q,coll,hk,cq);
        fprintf(stderr,"final(inv) start: coll=%d hk=%d crypto=%.0f\n",coll,hk,cq.c);
        for(long j=0;j<FIN;j++){
            double temp=50.0*pow(0.01,double(j)/FIN);
            Tree sC=C, sD=D; bool which=urand()<0.5;
            if(which){ if(urand()<0.05) refitLeaf(C,genOf(Q)); else mutate(C); }
            else { TT want={{0,0,0,0}}; for(int x=0;x<256;x++) if(x&1) want.w[Q.s[x]>>6]|=1ull<<(Q.s[x]&63);
                   if(urand()<0.1) refitLeaf(D,want); else mutate(D); }
            Perm Q2; int c2,k2; Crypto q2; double nw=evalHK(C,D,Q2,c2,k2,q2);
            if(nw<=cur || urand()<exp(-(nw-cur)/temp)){ cur=nw; Q=Q2; coll=c2; hk=k2; cq=q2;
                if(coll==0 && hk==0 && cq.c<bestScore){ bestScore=cq.c; bestP=Q; bestC=compact(C); bestD=compact(D); bcr=cq; nCirc++; } }
            else { C=sC; D=sD; }
        }
        fprintf(stderr,"final(inv) end: coll=%d hk=%d crypto=%.0f\n",coll,hk,cq.c);
    }
    if(bestScore<1e300){
        printf("EXACT DU=%d NL=%d crypto=%.0f (circuit-side hits %ld)\n",bcr.du,128-bcr.mw/2,bestScore,nCirc);
        FILE* o=fopen(out.c_str(),"w"); fprintf(o,"S"); for(int x=0;x<256;x++) fprintf(o," %d",bestP.s[x]); fprintf(o,"\nC "); serial(bestC,0,o); fprintf(o,"\n");
        if(useInv){ fprintf(o,"D "); serial(bestD,0,o); fprintf(o,"\n"); } fclose(o);
    } else printf("NO EXACT; last DU=%d NL=%d hd=%d/%d\n",cr.du,128-cr.mw/2,h1,h2);
}
