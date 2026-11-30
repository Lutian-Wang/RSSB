#define REUSE_APN
#include "apn_cost.cpp"
#include <sstream>
pair<W,W> literal_pair(W z,int budget,bool disjunction){
    // For OR, z is the zero set of the OR. For AND, z is the zero set of the AND.
    vector<W> possible;
    for(auto p:sig){if(p.t>budget)break;
        if(disjunction?!(p.f&z):!(~p.f&~z))possible.push_back(p.f);}
    for(auto a:possible)for(auto b:possible)
        if((disjunction?~(a|b):~(a&b))==z)return{a,b};
    abort();
}
int main(int argc,char**argv){
    if(argc!=6)return 1;init_swaps();int T=atoi(argv[1]);
    ifstream hit(argv[4]);string tag;int obsolete,a,basis[5];
    if(!(hit>>tag>>obsolete>>tag>>a>>tag))return 2;for(int& b:basis)hit>>b;
    int fw[32]{},bw[32]{},S[32];W words[5]{};
    for(int x=1;x<32;++x){fw[x]=fw[x&(x-1)]^basis[countr_zero(unsigned(x))];bw[fw[x]]=x;}
    for(int i=1;i<32;++i)for(int j=1;j<32;++j)if(gf5(i,j)==1)fi[i]=j;
    for(int x=0;x<32;++x){S[x]=bw[fi[fw[x^a]]]^a;
        for(int j=0;j<5;++j)words[j]|=W((S[x]>>j)&1)<<x;}
    int exact[5]={INF,INF,INF,INF,INF};auto f=fopen(argv[3],"rb");Physical p;
    if(!f)return 2;while(fread(&p,sizeof(p),1,f)==1){
        for(int j=0;j<5;++j){if(p.f==words[j])exact[j]=min(exact[j],p.t);
            if(p.f==~words[j])exact[j]=min(exact[j],p.t+22048);}}fclose(f);
    Pages db;physical(db,T,argv[2]);virtuals(db,T);Query5 oracle;
    FILE* out=fopen(argv[5],"w");fputs("S",out);for(int y:S)fprintf(out," %d",y);fputs("\n",out);
    for(int j=0;j<5;++j){W w=words[j];
        if(exact[j]<=T){fprintf(out,"C %d 0 %u\n",j,w);continue;}
        Split root;if(!oracle.viable(w,db,&root))return 3;vector<W> op;
        if(root.gate==8){auto [p,q]=literal_pair(w,T-dnor,true);op={p,q};}
        if(root.gate==3)op={~root.a,~root.b};
        if(root.gate==4){auto [p,q]=literal_pair(root.b,T-d3,false);op={~root.a,p,q};}
        if(root.gate==5){auto [p,q]=literal_pair(root.a,T-d4,false);auto [u,v]=literal_pair(root.b,T-d4,false);op={p,q,u,v};}
        if(root.gate==6){auto [p,q]=literal_pair(root.b,T-d21,true);op={p,q,~root.a};}
        if(root.gate==7){auto [p,q]=literal_pair(root.a,T-d22,true);auto [u,v]=literal_pair(root.b,T-d22,true);op={p,q,u,v};}
        fprintf(out,"C %d %d",j,root.gate);for(auto o:op)fprintf(out," %u",o);fputs("\n",out);
    }fclose(out);
}
