#include "projection.hpp"
int main(int argc,char** argv){
    if(argc!=6){std::cerr<<"usage: pairs lib4 lib5 number_sampled_per_5support hits seed\n";return 1;}
    prepare();Library lib;lib.load4(argv[1]);
    int samples=std::atoi(argv[3]);std::mt19937_64 rng(std::strtoull(argv[5],nullptr,10));
    Pool pool;
    for(int m=0;m<256;++m){
        if(std::popcount(unsigned(m))!=4)continue;
        if(rot(m,2)<m||rot(m,4)<m||rot(m,6)<m)continue;
        for(Word f=0;f<65536;f+=2)if(std::popcount(f)==8)pool.add(lib.lookup(m,f));
    }
    std::printf("4-input pool: tested %lld uniform %lld partitions %zu\n",pool.seen,pool.uniform,pool.families.size());std::fflush(stdout);
    if(samples){
        lib.load5(argv[2]);
        for(int m=0;m<256;++m){
            if(std::popcount(unsigned(m))!=5||rot(m,2)<m||rot(m,4)<m||rot(m,6)<m)continue;
            for(int i=0;i<samples;++i){
                auto [f,packed]=lib.five[rng()%lib.five.size()];
                pool.add({m,(packed&1)?~f:f,packed/2});
            }
        }
    }
    int n=int(pool.families.size());long long entries=0;
    for(auto& f:pool.families)entries+=f.entries.size();
    std::printf("whole pool: tested %lld uniform %lld partition classes %d affine representatives %lld\n",pool.seen,pool.uniform,n,entries);std::fflush(stdout);
    std::array<Byte,16> spread{};
    for(int i=0;i<16;++i)for(int j=0;j<4;++j)spread[i]|=((i>>j)&1)<<(2*j);
    Recorder out(argv[4],2);long long pairs=0,ok=0;
    for(int a=0;a<n;++a)for(int b=a+1;b<n;++b){
        ++pairs;auto& pa=pool.families[a];auto& pb=pool.families[b];
        if(!admissible_pair(pa.partition,pb.partition))continue;
        ++ok;
        for(auto& ga:pa.entries)for(auto& gb:pb.entries){
            Table s;
            for(int x=0;x<256;++x)s[x]=spread[ga.q[x]]|(spread[gb.q[x]]<<1);
            out.consider(s,{ga.g,gb.g},48);
        }
    }
    std::printf("compatible partitions %lld of %lld pairs; scored %lld; lowest recorded DU %d\n",ok,pairs,out.checked,out.best);
}

