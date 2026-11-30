#include "shortlib.hpp"
#include <unordered_map>
#include "quota.hpp"
using U=uint64_t;
struct Lift{
    U chunk[3][4][256]{};
    explicit Lift(int mask){
        for(int x=0;x<64;++x)for(int j=0;j<3;++j){
            int l=index_n(rotate_n(x,-2*j,6),mask);
            for(int b=0;b<256;++b)if(b>>(l%8)&1)chunk[j][l/8][b]|=1ull<<x;}
    }
    U at(int j,W w)const{return chunk[j][0][w&255]|chunk[j][1][(w>>8)&255]|chunk[j][2][(w>>16)&255]|chunk[j][3][w>>24];}
};
int main(int argc,char**argv){
    if(argc!=4)return 1;Lib lib;lib.load(argv[1]);FILE* out=fopen(argv[2],"w");int limit=atoi(argv[3]);
    U input[8]{},domain[8]{},variable=0;int local[6][64];
    for(int x=0;x<64;++x){int y=index_n(x,21);domain[y]|=1ull<<x;variable|=U((x>>1)&1)<<x;
        for(int i=0;i<8;++i)if(popcount(unsigned(y&i))%2)input[i]|=1ull<<x;
        for(int m=0;m<6;++m)local[m][x]=index_n(x,63^(1<<m));}
    int best=64;unsigned long long prefixes=0,unknown=0,assignments=0,bijections=0,tested=0;
    map<tuple<int,int,int>,int> records;
    for(int i=0;i<6;++i){int mask=63^(1<<i);Lift exp(mask);
        for(const auto& e:lib.v){
            U u=exp.at(0,e.word),v=exp.at(1,e.word),w=exp.at(2,e.word);
            if(popcount(u^v)!=32||popcount(u^v^w)!=32)continue;
            U output[8]={0,u,v,u^v,w,w^u,w^v,u^v^w};
            for(int p=0;p<2;++p)if(e.t[p]<=cap){
                bool ok=true;
                for(int a=1;a<8&&ok;++a)for(int b=1;b<a;++b){
                    int x=popcount(output[a]^input[b]),y=popcount(output[b]^input[a]);
                    if(p && popcount(unsigned(a^b))%2)y=64-y;
                    if(x!=y){ok=false;break;}}
                if(!ok)continue;
                // A bound on every vectorial Walsh coefficient also bounds each coordinate.
                for(int a=1;a<64&&ok;++a){U linear=0;
                    static U chars[64]{};if(!chars[a])for(int x=0;x<64;++x)if(popcount(unsigned(a&x))%2)chars[a]|=1ull<<x;
                    linear=chars[a];for(int j=1;j<8;++j)if(abs(64-2*popcount(output[j]^linear))>32){ok=false;break;}}
                if(!ok)continue;++prefixes;U fib[8];int packed[64];
                for(int y=0;y<8;++y){int a=y^(p?7:0);
                    fib[y]=(a&1?u:~u)&(a&2?v:~v)&(a&4?w:~w);
                    for(U b=fib[y];b;b&=b-1)packed[countr_zero(b)]=((y&1)|((y&2)<<1)|((y&4)<<2));}
                U must=0,known=0;
                for(int a=0;a<8;++a)for(int b=0;b<8;++b){U x=domain[a]&fib[b],y=domain[b]&fib[a];
                    if(!(y&variable))known|=x;else if(!(y&~variable)){known|=x;must|=x;}}
                for(int m=0;m<6;++m){
                    W one=0,zero=0;for(U q=known;q;q&=q-1){int x=countr_zero(q);W b=1u<<local[m][x];
                        if(must>>x&1)one|=b;else zero|=b;}
                    if(one&zero)continue;W free=~(one|zero);
                    auto inspect=[&](W f){
                        if(popcount(f)==16){++assignments;
                            B tab[64];bool good=true;int h[64];
                            for(int x=0;x<64;++x)h[x]=(f>>local[m][x])&1;
                            for(int x=0;x<64;++x)tab[x]=packed[x]|(h[x]<<1)|(h[rotate_n(x,-2,6)]<<3)|(h[rotate_n(x,-4,6)]<<5);
                            for(int x=0;x<64;++x)if(tab[tab[x]]!=x){good=false;break;}
                            if(good){++bijections;int gt=lib.time(f);
                                if(gt<=cap){++tested;auto props=check_n(tab,6);
                                    if(props.du<=16 && props.lin<=32){
                                        auto key=tuple{props.du,props.lin,props.deg};int fs=max(e.t[p],gt);
                                        if(!records.count(key)||records[key]>fs){
                                            records[key]=fs;best=min(best,props.du);
                                            fprintf(out,"2 %d %d %d %d %d -1 %d %u %d %d %u %d",props.du,props.lin,props.deg,props.fp,fs,mask,p?~e.word:e.word,e.t[p],63^(1<<m),f,gt);
                                            for(auto y:tab)fprintf(out," %d",int(y));fprintf(out,"\n");fflush(out);
                                        }
                                    }
                                }
                            }
                        }
                    };
                    if(popcount(free)>limit){
                        vector<Constraint> rows;
                        for(int a=0;a<8;++a)for(int b=0;b<8;++b){
                            U from=domain[a]&fib[b];if(!from)continue;W bits=0,doubles=0;
                            for(U xs=from;xs;xs&=xs-1){W z=1u<<local[m][countr_zero(xs)];doubles|=z&bits;bits|=z;}
                            rows.push_back({bits,doubles,popcount(domain[b]&fib[a]&variable)});
                        }
                        complete_word(rows,one,zero,inspect);
                    }else for(W s=free;;s=(s-1)&free){inspect(one|s);if(!s)break;}
                }
            }
        }
        printf("support %d prefixes %llu high_free_skips %llu best %d\n",mask,prefixes,unknown,best);fflush(stdout);
    }
    printf("COMPLETE prefixes=%llu skipped_free_over_%d=%llu assignments=%llu involutions_before_cost=%llu fully_scored=%llu best=%d\n",prefixes,limit,unknown,assignments,bijections,tested,best);fclose(out);
}
