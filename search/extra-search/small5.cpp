#include "shortlib.hpp"
#include <unordered_map>
// Simultaneously permuting the input and output wires preserves involution and time.
// Fix a least-delay coordinate at bit 0; permutations of bits 1..4 canonicalize its truth word.
constexpr int Ulist[4]={8,6,4,4}, Llist[4]={16,16,16,12};
int level=0,optimal[4]{},runmax=0;W parity[32],blocks[4];
array<array<int,32>,24> perms;
unordered_map<W,int> times;FILE* hits;
unsigned long long tested=0,partial=0,fullnum=0;
void init(){
    for(int x=0;x<32;++x){blocks[x%4]|=1u<<x;for(int a=0;a<32;++a)if(popcount(unsigned(a&x))&1)parity[a]|=1u<<x;}
    array<int,4> p{1,2,3,4};int i=0;do{
        for(int x=0;x<32;++x){int y=x&1;for(int j=0;j<4;++j)y|=((x>>(j+1))&1)<<p[j];perms[i][x]=y;}
        ++i;
    }while(next_permutation(p.begin(),p.end()));
}
bool canonical(W f){
    for(const auto& p:perms){W g=0;for(W w=f;w;w&=w-1)g|=1u<<p[countr_zero(w)];if(g<f)return false;}return true;
}
int walsh(W f){int m=0;for(auto p:parity)m=max(m,abs(32-2*popcount(p^f)));return m;}
struct Function{W w;int t,l;};
struct Task{W a,b;bool diagonal;};
struct Complete{
    const Function& f;const Function& g;int allowed,umin;array<Task,10> jobs{};int ct=0;
    array<B,32> s{};array<W,5> out{};W assigned=0;int dc[32][32]{};
    Complete(const Function& a,const Function& b,int opts,int maxU):f(a),g(b),allowed(opts),umin(maxU){}
    bool solved()const{for(int i=0;i<4;++i)if((allowed>>i&1)&&!optimal[i])return false;return true;}
    bool change(int x,int y,int step){
        bool ok=true;
        if(step<0)assigned^=1u<<x;
        for(W rem=assigned;rem;rem&=rem-1){int z=countr_zero(rem);auto& v=dc[x^z][y^s[z]];
            v+=step;if(v>umin/2)ok=false;}
        if(step>0){s[x]=y;assigned|=1u<<x;}
        for(int j=2;j<5;++j)if(y>>j&1)out[j]^=1u<<x;
        return ok;
    }
    void finish(){
        ++fullnum;int t=max(f.t,g.t);
        for(int j=2;j<5;++j){auto it=times.find(out[j]);if(it==times.end()||it->second<f.t||it->second>level)return;t=max(t,it->second);}
        auto m=check_n(s.data(),5);if(!m.inv)abort();
        for(int i=0;i<4;++i)if((allowed>>i&1)&&!optimal[i]&&m.du<=Ulist[i]&&m.lin<=Llist[i]){
            optimal[i]=t;fprintf(hits,"HIT 5 %d %d %d %d %d %d %d",Ulist[i],Llist[i],t,m.du,m.lin,m.deg,m.fp);
            for(int x:s)fprintf(hits," %d",x);fprintf(hits,"\n");fflush(hits);
        }
    }
    void visit(int i,W a,W b){
        if(solved())return;
        if(!a){if(++i==ct)finish();else visit(i,jobs[i].a,jobs[i].b);return;}
        int x=countr_zero(a);W bit=1u<<x,next=a^bit;
        W options=jobs[i].diagonal?a:b;
        for(W ys=options;ys;ys&=ys-1){int y=countr_zero(ys);W mark=1u<<y;
            bool ok=change(x,y,1);if(y!=x){if(!change(y,x,1))ok=false;}
            if(ok)visit(i,jobs[i].diagonal?(next&~mark):next,b&~mark);
            if(y!=x)change(y,x,-1);change(x,y,-1);
            if(solved())return;
        }
    }
    void run(const array<W,4>& fibers){
        for(int a=0;a<4;++a)for(int b=a;b<4;++b){W f1=blocks[a]&fibers[b],f2=blocks[b]&fibers[a];
            if(popcount(f1)!=popcount(f2))return;if(f1)jobs[ct++]={f1,f2,a==b};}
        ++partial;
        sort(jobs.begin(),jobs.begin()+ct,[](Task a,Task b){return popcount(a.a)<popcount(b.a);});
        visit(0,jobs[0].a,jobs[0].b);
    }
};
int main(int argc,char**argv){
    if(argc!=4)return 1;init();Lib lib;lib.load(argv[1]);runmax=atoi(argv[2]);hits=fopen(argv[3],"w");
    vector<Function> all,anchors;for(auto&e:lib.v)for(int p=0;p<2;++p)if(e.t[p]<=runmax){
        W w=p?~e.word:e.word;int l=walsh(w);if(l<=16){all.push_back({w,e.t[p],l});times[w]=e.t[p];}}
    vector<Entry>().swap(lib.v);sort(all.begin(),all.end(),[](auto a,auto b){return tie(a.t,a.w)<tie(b.t,b.w);});
    for(auto f:all)if(canonical(f.w))anchors.push_back(f);
    vector<int> levels;for(auto f:all)if(f.t>=82585 &&(levels.empty()||levels.back()!=f.t))levels.push_back(f.t);
    const int lower[]={82585,84701,89466,93188};
    for(int lim:levels){level=lim;unsigned long long old=fullnum;int options=0;
        for(int i=0;i<4;++i)if(!optimal[i]&&level>=lower[i])options|=1<<i;
        if(!options)continue;
        for(auto f:anchors){if(f.t>level)break;int fopts=options;
            for(int i=0;i<4;++i)if(optimal[i]||f.l>Llist[i])fopts&=~(1<<i);
            if(!fopts)continue;
            for(auto g:all){
                if(g.t>level)break;if(g.t<f.t||popcount(f.w^g.w)!=16)continue;
                int active=fopts,maxU=0;
                for(int i=0;i<4;++i){if(optimal[i]||g.l>Llist[i])active&=~(1<<i);if(active>>i&1)maxU=max(maxU,Ulist[i]);}
                if(!active)continue;++tested;
                array<W,4> fib{~f.w&~g.w,f.w&~g.w,~f.w&g.w,f.w&g.w};
                if(popcount(blocks[0]&fib[1])!=popcount(blocks[1]&fib[0]) ||
                   popcount(blocks[0]&fib[2])!=popcount(blocks[2]&fib[0]) ||
                   popcount(blocks[1]&fib[2])!=popcount(blocks[2]&fib[1]))continue;
                int l=walsh(f.w^g.w);for(int i=0;i<4;++i)if(l>Llist[i])active&=~(1<<i);
                if(active){Complete c(f,g,active,maxU);c.run(fib);}
            }
        }
        printf("COMPLETE level=%d partial_pairs=%llu eligible_full=%llu this_level=%llu opt=%d,%d,%d,%d\n",level,partial,fullnum,fullnum-old,optimal[0],optimal[1],optimal[2],optimal[3]);fflush(stdout);
        if(optimal[0]&&optimal[1]&&optimal[2]&&optimal[3])break;
    }
    return 0;
}
