// Exhaust all one-coordinate replacements of each selected beam state.
#include "core.hpp"
#include <numeric>
#include <sstream>

using Code=std::uint64_t;
using Signature=std::array<Code,8>;
struct Hash{size_t operator()(const Signature& s)const{
    Code h=14695981039346656037ull;for(Code c:s){h^=c;h*=1099511628211ull;h^=h>>27;}return h;
}};
Code function_code(Gen g){
    static std::unordered_map<Code,Code> known;
    if(auto it=known.find(key(g));it!=known.end())return it->second;
    int essential=0;Word first=bit(g,0);
    for(int i=0;i<8;++i)if(g.mask>>i&1)for(int x=0;x<256;++x)
        if(bit(g,x)!=bit(g,x^(1<<i))){essential|=1<<i;break;}
    Word word=0;
    for(int x=0;x<256;++x)if((x&~essential)==0 && Word(bit(g,x))!=first)
        word|=Word{1}<<index_for[essential][x];
    return known[key(g)]=(Code(essential)<<32)|word;
}
Signature signature(const std::vector<Gen>& gs){
    Signature s;for(int i=0;i<8;++i)s[i]=function_code(gs[i]);std::sort(s.begin(),s.end());return s;
}
struct Parities{
    int p[32],b[32]{};
    Parities(){std::iota(p,p+32,0);}
    std::pair<int,int> root(int i)const{
        int v=0;while(p[i]!=i){v^=b[i];i=p[i];}return {i,v};
    }
    bool opposite(int i,int j){
        auto [a,u]=root(i);auto [c,v]=root(j);
        if(a==c)return u!=v;
        p[a]=c;b[a]=u^v^1;return true;
    }
};
struct Profile{int du=0,lin=0,degree=0,time=0,top_count=0;};
bool profile(const Table& s,int cap,Profile& p){
    static auto differences=[](){
        std::vector<int> a(255);std::iota(a.begin(),a.end(),1);
        std::stable_sort(a.begin(),a.end(),[](unsigned x,unsigned y){return std::popcount(x)<std::popcount(y);});
        return a;
    }();
    int hist[129]{};
    for(int a:differences){
        std::array<Byte,256> row{};int skip=a&-a;
        for(int z=0;z<256;z+=2*skip)for(int x=z;x<z+skip;++x){
            int n=++row[s[x]^s[x^a]];if(2*n>cap)return false;
            ++hist[n];p.du=std::max(p.du,2*n);
        }
    }
    p.top_count=20*hist[p.du/2]+hist[p.du/2-1];
    auto scores=metrics(s,8,p.du);p.lin=scores.lin;p.degree=scores.degree;return true;
}
struct State{std::vector<Gen> gs;Table s;Signature id;Profile p;};
using Rank=std::array<int,5>;
Rank rank_for(Profile p,int track){
    switch(track){
        case 0:return {p.du,p.top_count,p.lin,-p.degree,p.time};
        case 1:return {p.lin,p.du,-p.degree,p.top_count,p.time};
        case 2:return {p.du,p.lin,-p.degree,p.time,p.top_count};
        default:return {p.lin,p.du,p.top_count,-p.degree,p.time};
    }
}
std::vector<State> choose(const std::vector<State>& options,int width){
    std::array<std::vector<int>,4> orders;
    for(int k=0;k<4;++k){
        auto& v=orders[k];v.resize(options.size());std::iota(v.begin(),v.end(),0);
        std::stable_sort(v.begin(),v.end(),[&](int i,int j){return rank_for(options[i].p,k)<rank_for(options[j].p,k);});
    }
    std::vector<State> beam;std::vector<bool> used(options.size());
    for(size_t i=0;i<options.size()&&int(beam.size())<width;++i)for(auto& v:orders){
        int j=v[i];if(!used[j]&&int(beam.size())<width){beam.push_back(options[j]);used[j]=true;}
    }return beam;
}
struct Search{
    const Library& lib;int cap;
    std::ofstream saved;
    std::map<std::tuple<int,int,int>,int> records;
    std::unordered_set<Signature,Hash> visited;
    long long supports=0,consistent=0,words=0,states=0,scored=0;
    int best=256;
    Search(const Library& l,int threshold,const char* hits):lib(l),cap(threshold),saved(hits){}
    void add(const Table& s,std::vector<Gen> gs,std::vector<State>& options){
        auto id=signature(gs);if(!visited.insert(id).second)return;
        ++states;Profile p;if(!profile(s,cap,p))return;++scored;
        for(auto g:gs)p.time=std::max(p.time,g.fs);
        if(period(s)==8){
            best=std::min(best,p.du);
            auto [it,fresh]=records.emplace(std::tuple{p.du,p.lin,p.degree},p.time);
            if(fresh||p.time<it->second){
                it->second=p.time;
                saved<<"8 "<<p.du<<" "<<p.lin<<" "<<p.degree<<" "<<p.time;
                for(auto g:gs)saved<<" "<<g.mask<<" "<<g.f<<" "<<g.fs;
                saved<<"\n";saved.flush();
            }
        }
        options.push_back({std::move(gs),s,id,p});
    }
    void expand(const State& state,std::vector<State>& options){
        Table inverse;for(int x=0;x<256;++x)inverse[state.s[x]]=x;
        for(int j=0;j<8;++j){
            std::unordered_set<Code> locals{function_code(state.gs[j])};
            for(unsigned mask=0;mask<256;++mask){
                if(std::popcount(mask)!=5)continue;++supports;
                Parities d;bool possible=true;int bitmask=1<<j;
                for(int y=0;y<256&&possible;++y)if(!(y&bitmask))
                    possible=d.opposite(index_for[mask][inverse[y]],index_for[mask][inverse[y^bitmask]]);
                if(!possible)continue;++consistent;
                Word by_root[32]{},w=0;std::vector<Word> blocks;
                for(int i=0;i<32;++i){
                    auto [root,color]=d.root(i);by_root[root]|=Word{1}<<i;if(color)w|=Word{1}<<i;
                }
                for(auto v:by_root)if(v)blocks.push_back(v);
                if(blocks.empty()||blocks.size()>16)std::exit(4);
                unsigned total=1u<<(blocks.size()-1);
                for(unsigned h=0;h<total;++h){
                    if(h)w^=blocks[std::countr_zero(h)];
                    ++words;Gen g=lib.lookup(mask,w);if(g.fs>115200 || !locals.insert(function_code(g)).second)continue;
                    auto gs=state.gs;gs[j]=g;
                    Table candidate;for(int x=0;x<256;++x)candidate[x]=(state.s[x]&~bitmask)|(bit(g,x)<<j);
                    if(!bijective(candidate))std::exit(5);
                    add(candidate,std::move(gs),options);
                }
            }
        }
    }
};
int main(int argc,char** argv){
    if(argc<8){std::cerr<<"usage: refine8 lib4 lib5 width rounds DU-cap hits seedfile...\n";return 1;}
    prepare();Library lib;lib.load4(argv[1]);lib.load5(argv[2]);
    int width=std::atoi(argv[3]),rounds=std::atoi(argv[4]);
    Search job(lib,std::atoi(argv[5]),argv[6]);std::vector<State> options;
    for(int k=7;k<argc;++k){
        std::ifstream in(argv[k]);std::string line;
        while(std::getline(in,line)){
            std::istringstream row(line);int r,du,l,d,t;
            if(!(row>>r>>du>>l>>d>>t)||du>job.cap)continue;
            std::vector<Gen> base,gs;for(int i=0;i<r;++i){Gen g;row>>g.mask>>g.f>>g.fs;base.push_back(lib.lookup(g.mask,g.f));}
            for(int i=0;i<8;++i)gs.push_back(shifted(base[i%r],i-i%r));
            Table s=materialize(gs);if(!bijective(s))return 3;job.add(s,std::move(gs),options);
        }
    }
    for(int round=1;round<=rounds&&!options.empty();++round){
        auto beam=choose(options,width);options.clear();
        for(auto& state:beam)job.expand(state,options);
        std::printf("round %d/%d parents=%zu retained=%zu supports=%lld consistent=%lld words=%lld distinct=%lld accepted=%lld best=%d\n",
            round,rounds,beam.size(),options.size(),job.supports,job.consistent,job.words,job.states,job.scored,job.best);
        std::fflush(stdout);
    }
    std::puts("COMPLETE");
}
