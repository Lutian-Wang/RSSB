#define main transposition_reference_main
#include "small5.cpp"
#undef main
#include <set>
using Buckets=array<array<vector<W>,256>,4>;
struct Cell{W from,to;};
vector<W> choices(const vector<Cell>& cells,int j,const Buckets& bybyte){
    W must=0,known=0;W bit=parity[1<<j];vector<pair<W,int>> counts;
    for(auto c:cells){
        int need=popcount(c.to&bit),size=popcount(c.from);
        if(!need)known|=c.from;
        else if(need==size){must|=c.from;known|=c.from;}
        else counts.emplace_back(c.from,need);
    }
    int bank=0,top=0;
    for(int k=0;k<4;++k){int v=popcount((known>>(8*k))&255);
        if(v>top){top=v;bank=k;}}
    unsigned free=(~known>>(8*bank))&255,ones=(must>>(8*bank))&255;
    vector<W> valid;
    for(unsigned a=free;;a=(a-1)&free){
        for(auto w:bybyte[bank][a|ones]){
            if((w&known)!=must)continue;
            bool ok=true;for(auto [domain,need]:counts)if(popcount(w&domain)!=need){ok=false;break;}
            if(ok)valid.push_back(w);
        }
        if(!a)break;
    }return valid;
}
int main(int argc,char**argv){
    if(argc!=4)return 1;init();Lib lib;lib.load(argv[1]);runmax=atoi(argv[2]);hits=fopen(argv[3],"w");
    vector<Function> all,anchors;for(auto&e:lib.v)for(int p=0;p<2;++p)if(e.t[p]<=runmax){
        W w=p?~e.word:e.word;int l=walsh(w);if(l<=16){all.push_back({w,e.t[p],l});times[w]=e.t[p];}}
    vector<Entry>().swap(lib.v);sort(all.begin(),all.end(),[](auto a,auto b){return tie(a.t,a.w)<tie(b.t,b.w);});
    for(auto f:all)if(canonical(f.w))anchors.push_back(f);
    const int lower[]={82585,84701,89466,93188};
    vector<int> levels;for(auto f:all)if(f.t>=lower[0]&&(levels.empty()||levels.back()!=f.t))levels.push_back(f.t);
    for(int z:levels){
        level=z;int mask=0;for(int i=0;i<4;++i)if(!optimal[i]&&level>=lower[i])mask|=1<<i;
        if(!mask)continue;
        int maxL=(mask&7)?16:12;Buckets bank;vector<Function> permitted;
        for(auto f:all){if(f.t>level)break;if(f.l>maxL)continue;permitted.push_back(f);
            for(int k=0;k<4;++k)bank[k][(f.w>>(8*k))&255].push_back(f.w);}
        unsigned long long count=0,before=partial,combinations=0;
        for(auto f:anchors){
            if(f.t>level)break;if(f.l>maxL)continue;int active=mask;
            for(int i=0;i<4;++i)if(optimal[i]||f.l>Llist[i])active&=~(1<<i);
            if(!active)continue;++count;
            for(auto g:permitted){
                if(g.t<f.t||popcount(f.w^g.w)!=16)continue;
                int opts=active;for(int i=0;i<4;++i)if(optimal[i]||g.l>Llist[i])opts&=~(1<<i);
                if(!opts)continue;
                W fib[4]={~f.w&~g.w,f.w&~g.w,~f.w&g.w,f.w&g.w};
                // Marginal balance of f and g guarantees all four fiber sizes are eight.
                if(popcount(blocks[0]&fib[1])!=popcount(blocks[1]&fib[0])||
                   popcount(blocks[0]&fib[2])!=popcount(blocks[2]&fib[0])||
                   popcount(blocks[1]&fib[2])!=popcount(blocks[2]&fib[1]))continue;
                int l=walsh(f.w^g.w);for(int i=0;i<4;++i)if(l>Llist[i])opts&=~(1<<i);if(!opts)continue;
                vector<Cell> cells;for(int a=0;a<4;++a)for(int b=0;b<4;++b){
                    W x=blocks[a]&fib[b],y=blocks[b]&fib[a];if(popcount(x)!=popcount(y))abort();if(x)cells.push_back({x,y});
                }++partial;
                auto c=choices(cells,2,bank);if(c.empty())continue;
                auto d=choices(cells,3,bank);if(d.empty())continue;
                auto e=choices(cells,4,bank);if(e.empty())continue;
                for(auto k:c)for(auto m:d)for(auto h:e){++combinations;
                    W fn[5]={f.w,g.w,k,m,h};B table[32];
                    for(int x=0;x<32;++x){int y=0;for(int j=0;j<5;++j)y|=((fn[j]>>x)&1)<<j;table[x]=y;}
                    bool ok=true;for(int x=0;x<32;++x)if(table[table[x]]!=x){ok=false;break;}if(!ok)continue;
                    auto v=check_n(table,5);int t0=0;for(auto w:fn)t0=max(t0,times.at(w));
                    for(int i=0;i<4;++i)if((opts>>i&1)&&!optimal[i]&&v.du<=Ulist[i]&&v.lin<=Llist[i]){
                        optimal[i]=t0;fprintf(hits,"HIT 5 %d %d %d %d %d %d %d",Ulist[i],Llist[i],t0,v.du,v.lin,v.deg,v.fp);
                        for(int y:table)fprintf(hits," %d",y);fprintf(hits,"\n");fflush(hits);
                    }
                }
            }
            if(count%256==0){printf("level %d anchors %llu\n",level,count);fflush(stdout);}
        }
        printf("COMPLETE level=%d anchors=%llu candidates=%zu compatible_prefix=%llu completions=%llu opt=%d,%d,%d,%d\n",
            level,count,permitted.size(),partial-before,combinations,optimal[0],optimal[1],optimal[2],optimal[3]);fflush(stdout);
        if(optimal[0]&&optimal[1]&&optimal[2]&&optimal[3])break;
    }return 0;
}
