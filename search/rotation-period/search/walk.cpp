#include "core.hpp"
#include <cmath>
#include <sstream>

struct DSU {
    std::array<Byte,32> parent{}, offset{};
    DSU(){for(int i=0;i<32;++i)parent[i]=i;}
    std::pair<int,int> get(int i)const{
        int p=0;while(parent[i]!=i){p^=offset[i];i=parent[i];}return {i,p};
    }
    void join(int a,int b,int parity){
        auto [i,u]=get(a);auto [j,v]=get(b);
        if(i!=j){parent[j]=Byte(i);offset[j]=Byte(parity^u^v);}
    }
};
struct Literal { Byte a,b,parity; };
struct Clause { std::array<Literal,4> terms; int count=0; };
using Pairs=std::vector<std::pair<Byte,Byte>>;
Pairs collisions(const Table& s,int r,int j) {
    int mask=255;for(int k=j;k<8;k+=r)mask^=1<<k;
    std::array<std::vector<int>,256> fibers;
    for(int x=0;x<256;++x)fibers[s[x]&mask].push_back(x);
    Pairs pairs;
    for(auto& xs:fibers)for(int x:xs)for(int y:xs)if(x<y){
        int least=x*256+y;
        for(int k=r;k<8;k+=r){
            int a=rot(x,k),b=rot(y,k);
            if(a>b)std::swap(a,b);
            least=std::min(least,256*a+b);
        }
        if(least==256*x+y)pairs.emplace_back(Byte(x),Byte(y));
    }
    return pairs;
}
struct Solver {
    const Library& lib;
    std::mt19937_64& rng;
    int mask,r,nodes=0,max_nodes,wanted;
    std::vector<Gen> result;
    std::unordered_set<Word> tried;
    Solver(const Library& l,std::mt19937_64& ran,int m,int period,int budget,int sample):
        lib(l),rng(ran),mask(m),r(period),max_nodes(budget),wanted(sample){}
    void sample(const DSU& d){
        Word roots[32]{};Word base=0;int nr=0;
        for(int i=0;i<32;++i){
            auto [j,p]=d.get(i);roots[j]|=Word{1}<<i;
            if(p)base|=Word{1}<<i;
        }
        Word group[32];
        for(auto word:roots)if(word)group[nr++]=word;
        unsigned steps=nr<=8?1u<<(nr-1):128u;
        for(unsigned i=0;i<steps && int(result.size())<wanted;++i){
            Word flags=nr<=8?i:Word(rng());
            Word f=base;for(int j=0;j<nr-1;++j)if((flags>>j)&1)f^=group[j];
            if(std::popcount(f)!=16)continue;
            if(f&1u)f=~f;
            if(!tried.insert(f).second)continue;
            Gen g=lib.lookup(mask,f);if(g.fs<=115200)result.push_back(g);
        }
    }
    void visit(DSU d,const std::vector<Clause>& previous){
        if(++nodes>max_nodes || int(result.size())>=wanted)return;
        const std::vector<Clause>* current=&previous;std::vector<Clause> pending,next;
        for(;;){
            bool changed=false;next.clear();next.reserve(current->size());
            for(const auto& c:*current){
                Clause nc;bool covered=false;
                for(int k=0;k<c.count&&!covered;++k){
                    auto t=c.terms[k];auto [a,p]=d.get(t.a);auto [b,q]=d.get(t.b);
                    int v=t.parity^p^q;
                    if(a==b){covered=(v!=0);continue;}
                    if(a>b)std::swap(a,b);
                    bool duplicate=false;
                    for(int i=0;i<nc.count;++i){
                        auto other=nc.terms[i];
                        if(other.a==a&&other.b==b){
                            duplicate=true;if(other.parity!=v)covered=true;break;
                        }
                    }
                    if(!duplicate)nc.terms[nc.count++]={Byte(a),Byte(b),Byte(v)};
                }
                if(covered)continue;
                if(!nc.count)return;
                if(nc.count==1){auto t=nc.terms[0];d.join(t.a,t.b,1^t.parity);changed=true;}
                else next.push_back(nc);
            }
            pending.swap(next);current=&pending;
            if(!changed)break;
        }
        if(pending.empty()){sample(d);return;}
        const Clause* best=&pending[rng()%pending.size()];
        for(int i=0;i<5;++i){const auto& c=pending[rng()%pending.size()];if(c.count<best->count)best=&c;}
        auto t=best->terms[rng()%best->count];int first=int(rng()%4!=0)^t.parity;
        DSU branch=d;branch.join(t.a,t.b,first);visit(branch,pending);
        if(nodes<max_nodes&&int(result.size())<wanted){d.join(t.a,t.b,1^first);visit(d,pending);}
    }
    void run(const Pairs& pairs){
        std::vector<Clause> cs;cs.reserve(pairs.size());
        for(auto [x,y]:pairs){
            Clause c;
            for(int k=0;k<8;k+=r){
                int a=index_for[mask][turns[k][x]],b=index_for[mask][turns[k][y]];
                if(a!=b)c.terms[c.count++]={Byte(a),Byte(b),0};
            }
            if(!c.count)return;
            cs.push_back(c);
        }
        visit(DSU{},cs);
    }
};
struct Cost {int du;double energy;};
bool balance_profile=false;
int coordinate_linearity(Gen g){
    int n=std::popcount(unsigned(g.mask));
    if(n==4)g.f|=g.f<<16;
    static const auto characters=[](){
        std::array<Word,32> words{};
        for(unsigned a=0;a<32;++a)for(unsigned x=0;x<32;++x)
            if(std::popcount(a&x)%2)words[a]|=Word{1}<<x;
        return words;
    }();
    static std::unordered_map<Word,int> stored;
    auto [it,fresh]=stored.try_emplace(g.f,0);
    if(fresh)for(Word w:characters)it->second=std::max(it->second,8*std::abs(32-2*std::popcount(g.f^w)));
    return it->second;
}
void apply_balance(Cost& cost,const std::vector<Gen>& gs){
    if(!balance_profile)return;
    int maximum=0,sum=0;
    for(auto g:gs){int excess=std::max(0,coordinate_linearity(g)-96);maximum=std::max(maximum,excess);sum+=excess;}
    cost.energy+=0.22*maximum+0.42*sum/gs.size();
}
Cost evaluate(const Table& s,int r){
    static std::array<double,129> weights=[](){
        std::array<double,129> w{};for(int i=0;i<129;++i)w[i]=std::exp2(i/2.0)-1;return w;
    }();
    double sum=0;int biggest=0;
    for(int a=1;a<256;++a){
        bool rep=true;for(int k=r;k<8;k+=r)if(rot(a,k)<a){rep=false;break;}
        if(!rep)continue;
        int flag=a&-a;std::array<Byte,256> counts{};
        for(int i=0;i<256;i+=2*flag)for(int x=i;x<i+flag;++x)++counts[s[x]^s[x^a]];
        for(int n:counts){sum+=weights[n];biggest=std::max(biggest,n);}
    }
    return {2*biggest,0.65*(2*biggest)+0.35*(4*std::log2(sum))};
}
struct State{std::vector<Gen> gs;Table s;Cost cost;};
std::vector<State> read_seeds(const std::vector<std::string>& paths,int r,const Library& lib){
    std::vector<State> seeds;
    for(const auto& p:paths){
        std::ifstream in(p);std::string line;
        while(std::getline(in,line)){
            std::istringstream row(line);int n,du,lin,degree,fs;
            if(!(row>>n>>du>>lin>>degree>>fs) || n>r || r%n || du>84)continue;
            std::vector<Gen> base;
            for(int i=0;i<n;++i){Gen g;if(!(row>>g.mask>>g.f>>g.fs))std::exit(5);base.push_back(lib.lookup(g.mask,g.f));}
            std::vector<Gen> gs;
            for(int i=0;i<r;++i)gs.push_back(shifted(base[i%n],i-i%n));
            Table s=materialize(gs);
            if(!bijective(s)||differential(s,r,256)!=du){std::cerr<<"seed mismatch\n";std::exit(6);}
            Cost c=evaluate(s,r);apply_balance(c,gs);seeds.push_back({gs,s,c});
        }
    }
    std::sort(seeds.begin(),seeds.end(),[](const auto& a,const auto& b){return a.cost.energy<b.cost.energy;});
    return seeds;
}
int main(int argc,char** argv){
    if(argc<10){std::cerr<<"usage: walk r lib4 lib5 restarts steps seed hits seedfile1 seedfile2 ...\n";return 1;}
    prepare();
    balance_profile=std::getenv("WALK_BALANCE")!=nullptr;
    int r=std::atoi(argv[1]),restarts=std::atoi(argv[4]),steps=std::atoi(argv[5]);
    std::mt19937_64 rng(std::strtoull(argv[6],nullptr,10));
    Library lib;lib.load4(argv[2]);lib.load5(argv[3]);
    std::vector<int> masks;for(unsigned m=0;m<256;++m)if(std::popcount(m)==5)masks.push_back(m);
    std::vector<std::string> seedfiles(argv+8,argv+argc);
    auto seeds=read_seeds(seedfiles,r,lib);
    if(seeds.empty())return 2;
    Recorder out(argv[7],r);
    std::vector<State> elite;std::set<Table> elite_tables;
    int proposals=0,accepted=0;long long solutions=0;
    for(int restart=0;restart<restarts;++restart){
        State state=!elite.empty() && rng()%3==0 ? elite[rng()%elite.size()] :
            (rng()%5 ? seeds[rng()%std::min<size_t>(seeds.size(),8)] : seeds[rng()%seeds.size()]);
        for(int step=0;step<steps;++step){
            int j=rng()%r;
            int m=masks[rng()%masks.size()],mode=rng()%4;
            int oldmask=state.gs[j].mask;
            if(mode<=1){
                m=oldmask;
                while(std::popcount(unsigned(m))<5)m|=1u<<(rng()%8);
                if(mode==1){
                    int a=rng()%8,b=rng()%8;
                    while(!(m>>a&1))a=rng()%8;
                    while(m>>b&1)b=rng()%8;
                    m^=(1<<a)|(1<<b);
                }
            }
            Solver solver(lib,rng,m,r,r==2?65:32,16);
            solver.run(collisions(state.s,r,j));solutions+=solver.result.size();
            bool found=false;State chosen;
            int gmask=0;for(int i=j;i<8;i+=r)gmask|=1<<i;
            for(Gen g:solver.result){
                Table t=state.s;
                for(int x=0;x<256;++x){
                    t[x]&=~gmask;
                    for(int k=0;k<8;k+=r)t[x]|=bit(g,turns[k][x])<<(j+k);
                }
                bool equivalent=true;int d=t[0]^state.s[0];
                for(int x=1;x<256&&equivalent;++x)equivalent=((t[x]^state.s[x])==d);
                if(equivalent)continue;
                if(!bijective(t)){std::cerr<<"invalid solver solution\n";return 3;}
                ++proposals;Cost cost=evaluate(t,r);
                auto gs=state.gs;gs[j]=g;
                apply_balance(cost,gs);
                if(cost.du<=(balance_profile?48:std::min(48,out.best+6))){
                    out.consider(t,gs,48);
                    if(period(t)==r && cost.du<=out.best+(balance_profile?4:0) && !elite_tables.count(t)){
                        if(elite.size()>=96){
                            auto idx=rng()%elite.size();elite_tables.erase(elite[idx].s);elite[idx]={gs,t,cost};
                        }else elite.push_back({gs,t,cost});
                        elite_tables.insert(t);
                    }
                }
                double jitter=std::generate_canonical<double,36>(rng)*0.01;
                if(!found||cost.energy<chosen.cost.energy+jitter){
                    chosen={std::move(gs),t,cost};found=true;
                }
            }
            if(!found)continue;
            double temp=std::max(0.8,7.0*(1.0-double(step)/steps));
            if(chosen.cost.energy<=state.cost.energy ||
                std::generate_canonical<double,36>(rng)<std::exp((state.cost.energy-chosen.cost.energy)/temp)){
                state=std::move(chosen);++accepted;
            }
        }
        if(restart%5==4||restart+1==restarts){
            std::printf("r=%d restart=%d/%d proposals=%d accepted=%d best DU=%d solver solutions=%lld\n",r,restart+1,restarts,proposals,accepted,out.best,solutions);std::fflush(stdout);
        }
    }
}

