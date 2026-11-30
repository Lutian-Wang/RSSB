#include "fixed.hpp"
#include <bit>
#include <set>
using Table8=array<unsigned char,256>;
vector<int> repr,orb[5];int orb_n[256];
void orbits(){for(int x=0;x<256;++x){int m=x,k=1;while(rotl8(x,2*k)!=x)++k;
    for(int j=1;j<k;++j)m=min(m,rotl8(x,2*j));orb_n[x]=k;if(m==x){orb[k].push_back(x);if(x)repr.push_back(x);}}}
array<Bits,2> words(const Table8& s){
    array<Bits,2> g{};for(int x=0;x<256;++x)for(int j=0;j<2;++j)g[j].w[x/64]|=uint64_t(s[x]>>j&1)<<(x%64);return g;
}
void make_change(Table8& s,Bits flips,int j){
    for(int k=0;k<4;++k){uint64_t w=flips.w[k];while(w){
        int x=k*64+std::countr_zero(w);w&=w-1;
        for(int i=0;i<8;i+=2)s[rotl8(x,i)]^=1<<(j+i);
    }}
}
bool bij(const Table8& s){array<bool,256> used{};for(int y:s){if(used[y])return false;used[y]=true;}return true;}
bool invol(const Table8& s){for(int i=0;i<256;++i)if(s[s[i]]!=i)return false;return true;}
bool primitive(const Table8&s){for(int x=0;x<256;++x)if(s[rotl8(x,1)]!=rotl8(s[x],1))return true;return false;}
struct Sc{int du=0,lin=0;double c=0;};
Sc score(const Table8&s,int U,int L){
    Sc out;
    for(int a:repr){int ct[256]{};int w=a&-a;
        for(int z=0;z<256;z+=2*w)for(int x=z;x<z+w;++x)++ct[s[x]^s[x^a]];
        for(int c:ct){int v=2*c;out.du=max(out.du,v);int e=max(0,v-U);out.c+=8.*e*e*e;}
    }
    for(int b:repr){int h[256];for(int x=0;x<256;++x)h[x]=1-2*(std::popcount(unsigned(b&s[x]))%2);
        fwht(h);for(int w:h){int v=abs(w);out.lin=max(out.lin,v);double e=max(0,v-L)/4.;out.c+=e*e*e;}
    }return out;
}
int degree7(const Table8&s){
    array<int,8> mat{};for(int x=0;x<256;++x)for(int i=0;i<8;++i)if(!(x>>i&1))mat[i]^=s[x];
    array<int,8> piv{};int rank=0;
    for(int a:mat){while(a){int j=std::countr_zero(unsigned(a));if(piv[j])a^=piv[j];else{piv[j]=a;++rank;break;}}}
    return rank==8?7:sbox_mindeg(s.data());
}
void orbit_move(Table8& p,Random& rng,bool inv){
    int roll=rng.pick(100);int size=roll<91?4:roll<98?2:1;
    auto& list=orb[size];int a=list[rng.pick(list.size())],b=list[rng.pick(list.size())],offset=rng.pick(size);
    if(inv){
        // Conjugating by an equivariant orbit swap keeps the permutation involutive.
        array<unsigned char,256> sigma;std::iota(sigma.begin(),sigma.end(),0);
        if(a==b && size>1)offset=size/2;else if(a==b)return;
        for(int k=0;k<size;++k){int x=rotl8(a,2*k),y=rotl8(b,2*(k+offset));sigma[x]=y;sigma[y]=x;}
        Table8 q;for(int x=0;x<256;++x)q[sigma[x]]=sigma[p[x]];p=q;
    }else{
        int u=p[a],v=p[b];
        for(int k=0;k<size;++k){p[rotl8(a,2*k)]=rotl8(v,2*(k+offset));
            if(a!=b)p[rotl8(b,2*k)]=rotl8(u,2*(k-offset));}
    }
}
struct Best{
    int u,l,i;string output;int records=0,evaluated=0,dd=999,ll=999,deg=0;double best=1e80;
    bool observe(const Table8& s,const array<Fixed,2>& tr,const Sc& c){
        if(!primitive(s) || invol(s)!=bool(i))return false;
        ++evaluated;
        double cost=1000.*max(0,c.du-u)+80.*max(0,c.lin-l);
        if(cost>best)return false;
        int d=degree7(s);cost+=10*(7-d)+1e-4*c.c;
        if(cost>=best)return false;
        best=cost;dd=c.du;ll=c.lin;deg=d;++records;
        ofstream f(output);f<<"S";for(int y:s)f<<" "<<y;
        for(int j=0;j<2;++j){f<<"\nC"<<j<<" ";tr[j].write(f);}f<<"\n";
        return c.du<=u && c.lin<=l && d==7;
    }
};
int main(int argc,char**argv){
    if(argc!=11)return 1;if(!lib.load(argv[1]))return 2;
    int bound=atoi(argv[2]),U=atoi(argv[4]),L=atoi(argv[5]),inv=atoi(argv[6]),steps=atoi(argv[8]);
    string shape=argv[3];Random rng(strtoull(argv[7],nullptr,10));LeafPool pool(leftover(bound,shape));orbits();
    ifstream in(argv[9]);string tag,line;in>>tag;Table8 p;for(auto& y:p){int a;in>>a;y=a;}
    getline(in,line);getline(in,line);
    array<Fixed,2> tr{Fixed(pool,shape,rng),Fixed(pool,shape,rng)};
    for(int j=0;j<2;++j){istringstream st(line);st>>tag;tr[j].read_node(st,0,rng,j);}
    auto g=words(p);if(dist(g[0],tr[0].n[0].b)||dist(g[1],tr[1].n[0].b)||!bij(p)||invol(p)!=bool(inv))return 4;
    Table8 circuit=p;auto c=score(p,U,L);Best best{U,L,inv,argv[10]};
    auto original=tr;auto initial=p;
    int coupled=0,valid=0,moves=0;bool hit=false;
    // A feasible-only phase also visits neutral circuits and accepts changes producing a new bijection.
    for(int i=0;i<steps/3&&!hit;++i){
        int j=rng.pick(2);auto& t=tr[j];int id=t.leaves[rng.pick(t.leaves.size())],h;
        auto old=t.n[0].b;int k=t.propose(id,old,rng,h,0);
        if(h>14||t.n[id].key==k)continue;
        auto delta=tt_and(t.sensitive(id),tt_xor(t.n[id].b,pool.values[k]));
        if(!h){if(rng.pick(5)==0)t.set(id,k);continue;}
        Table8 q=circuit;make_change(q,delta,j);
        if(!bij(q)||invol(q)!=bool(inv))continue;
        ++valid;auto cq=score(q,U,L);int prior=t.n[id].key;t.set(id,k);
        hit=best.observe(q,tr,cq);
        if(hit||cq.c<=c.c||rng.real()<exp((c.c-cq.c)/1600.)){circuit=q;c=cq;}
        else t.set(id,prior);
    }
    p=circuit;g=words(p);
    int h[2]={0,0};double temperature=300,lambda=45;
    for(int i=steps/3;i<steps&&!hit;++i){
        if((i&255)==0){double f=double(i-steps/3)/(steps-steps/3);temperature=1100*pow(.003,f);lambda=80*pow(35.,f);}
        if(rng.pick(128)==0){
            ++moves;auto q=p;orbit_move(q,rng,inv);if(q==p)continue;auto qg=words(q);
            int a=dist(qg[0],tr[0].n[0].b),b=dist(qg[1],tr[1].n[0].b);
            auto cq=score(q,U,L);double delta=cq.c-c.c+lambda*(a+b-h[0]-h[1]);
            if(delta<=0 || rng.real()<exp(-delta/temperature)){p=q;g=qg;h[0]=a;h[1]=b;c=cq;}
        }else{
            int j=rng.pick(2);auto& t=tr[j];int id=t.leaves[rng.pick(t.leaves.size())],h2;
            int k=t.propose(id,g[j],rng,h2,4);if(k==t.n[id].key)continue;
            if(h2>h[j]&&rng.real()>=exp(-lambda*(h2-h[j])/temperature))continue;
            auto old=t.n[0].b;t.set(id,k);h[j]=h2;
            auto delta=tt_xor(old,t.n[0].b);if(!tt_pop(delta))continue;
            make_change(circuit,delta,j);
            if(h[0]+h[1]<=16 && bij(circuit)&&invol(circuit)==bool(inv)){++coupled;
                hit=best.observe(circuit,tr,score(circuit,U,L));}
        }
    }
    auto end=words(circuit);if(dist(end[0],tr[0].n[0].b)||dist(end[1],tr[1].n[0].b))return 6;
    cout<<"bound "<<bound<<" target "<<U<<" "<<L<<" 7 inv "<<inv<<" seed "<<argv[7]<<" hit "<<hit
        <<" best "<<best.dd<<" "<<best.ll<<" "<<best.deg<<" feasible "<<valid<<" coupled "<<coupled
        <<" orbit_proposals "<<moves<<" scored_r2 "<<best.evaluated<<" steps_budget "<<steps<<endl;
}
