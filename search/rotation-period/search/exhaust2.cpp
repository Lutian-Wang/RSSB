#include "projection.hpp"
struct Bits { std::uint64_t w[4]{}; };
struct Filter {
    unsigned short restricted[4][256]{};
    Bits lifted[4][4][256]{};
    std::array<Byte,65536> short_ok{};
    explicit Filter(int mask){
        for(int bank=0;bank<4;++bank)for(int b=0;b<256;++b){
            for(int h=0;h<16;++h){
                int j=index_for[mask][17*h];
                if(j/8==bank && (b>>(j%8)&1))restricted[bank][b]|=1u<<h;
            }
            for(int t=0;t<4;++t)for(int x=0;x<256;++x){
                int j=index_for[mask][turns[2*t][x]];
                if(j/8==bank && (b>>(j%8)&1))lifted[t][bank][b].w[x/64]|=std::uint64_t{1}<<(x%64);
            }
        }
        for(unsigned w=0;w<65536;++w){
            if(std::popcount(w)!=8||std::popcount(w&0x8421)!=2)continue;
            unsigned other=0;
            for(int x=0;x<16;++x)other|=((w>>(((x<<2)|(x>>2))&15))&1)<<x;
            short_ok[w]=std::popcount(w^other)==8;
        }
    }
    bool accepts(Word f) const{
        std::array<int,4> part{};
        unsigned w=0;for(int b=0;b<4;++b){part[b]=(f>>(8*b))&255;w|=restricted[b][part[b]];}
        if(!short_ok[w])return false;
        Bits v[4];
        for(int t=0;t<4;++t)
            for(int z=0;z<4;++z)
                v[t].w[z]=lifted[t][0][part[0]].w[z]|lifted[t][1][part[1]].w[z]|
                           lifted[t][2][part[2]].w[z]|lifted[t][3][part[3]].w[z];
        int n[4]{};
        for(int z=0;z<4;++z){
            auto ab=v[0].w[z]^v[1].w[z];
            auto abc=ab^v[2].w[z];
            n[0]+=std::popcount(ab);n[1]+=std::popcount(v[0].w[z]^v[2].w[z]);
            n[2]+=std::popcount(abc);n[3]+=std::popcount(abc^v[3].w[z]);
        }
        return n[0]==128 && n[1]==128 && n[2]==128 && n[3]==128;
    }
};
using Short=std::array<Byte,16>;
bool compatible(const Short& a,const Short& b){
    unsigned seen=0;
    for(int i=0;i<16;++i){
        unsigned v=1u<<(4*a[i]+b[i]);
        if(v&seen)return false;
        seen|=v;
    }
    return true;
}
int main(int argc,char** argv){
    if(argc!=4){std::cerr<<"usage: exhaust2 lib5 maxfs hits\n";return 1;}
    const int bound=std::atoi(argv[2]);prepare();Library lib;lib.load5(argv[1]);
    Pool pool;
    for(unsigned m=0;m<256;++m){
        if(std::popcount(m)!=5||rot(m,2)<int(m)||rot(m,4)<int(m)||rot(m,6)<int(m))continue;
        Filter filter(m);
        for(auto [f,v]:lib.five)if(v/2<=bound && filter.accepts(f))pool.add({int(m),(v&1)?~f:f,v/2});
        std::printf("mask %02x complete uniform=%lld partitions=%zu\n",m,pool.uniform,pool.families.size());std::fflush(stdout);
    }
    std::vector<std::pair<Word,int>>().swap(lib.five);
    std::map<Short,std::vector<int>> by_short;
    for(int i=0;i<int(pool.families.size());++i){
        const auto& p=pool.families[i].partition;
        Short k{};std::array<int,16> ids;ids.fill(-1);int n=0;
        for(int x=0;x<16;++x){auto& v=ids[p[17*x]];if(v<0)v=n++;k[x]=v;}
        if(n!=4)std::exit(3);
        by_short[k].push_back(i);
    }
    long long total=0;
    for(auto a=by_short.begin();a!=by_short.end();++a)
        for(auto b=std::next(a);b!=by_short.end();++b)
            if(compatible(a->first,b->first))total+=a->second.size()*b->second.size();
    std::printf("projection pool complete; %zu short classes; %lld partition pairs survive the 16-input check\n",by_short.size(),total);std::fflush(stdout);
    Recorder out(argv[3],2);long long ok=0,examined=0;
    std::array<Byte,16> spread{};
    for(int i=0;i<16;++i)for(int j=0;j<4;++j)spread[i]|=((i>>j)&1)<<(2*j);
    int group=0;
    for(auto a=by_short.begin();a!=by_short.end();++a){
        for(auto b=std::next(a);b!=by_short.end();++b){
            if(!compatible(a->first,b->first))continue;
            for(int ia:a->second)for(int ib:b->second){
                auto& pa=pool.families[ia];auto& pb=pool.families[ib];++examined;
                if(!admissible_pair(pa.partition,pb.partition))continue;
                ++ok;
                for(auto& ga:pa.entries)for(auto& gb:pb.entries){
                    Table s;
                    for(int x=0;x<256;++x)s[x]=spread[ga.q[x]]|(spread[gb.q[x]]<<1);
                    out.consider(s,{ga.g,gb.g},48);
                }
            }
        }
        if(++group%25==0){std::printf("%d/%zu short classes, %lld/%lld pairs, best %d\n",group,by_short.size(),examined,total,out.best);std::fflush(stdout);}
    }
    std::printf("COMPLETE Fs=%d pairs=%lld of %lld compatible=%lld full maps scored=%lld best=%d\n",bound,examined,total,ok,out.checked,out.best);
}

