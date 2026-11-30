// Independent exclusion test for DU <= 42. Keeps raw projections, including
// distinct generators inducing equivalent output labels or input partitions.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <map>
#include <vector>

using U8=std::uint8_t;
using U16=std::uint16_t;
using U32=std::uint32_t;
using Count=std::uint64_t;
using Nibbles=std::array<U8,256>;
using Pattern=std::array<U8,16>;
int rotate(int x, int k){ return ((x<<k)|(x>>(8-k)))&255; }
int index_of(int x,int mask){
    int result=0, bit=1;
    for(int i=0;i<8;++i)if(mask&(1<<i)){if(x&(1<<i))result|=bit;bit*=2;}
    return result;
}
struct Projector{
    U16 small[4][256]{};
    U8 expand[4][256][256]{};
    int label[65536];
    std::vector<Pattern> patterns;
    Projector(int mask){
        for(int x=0;x<256;++x){
            for(int j=0;j<4;++j){
                int index=index_of(rotate(x,(8-2*j)%8),mask);
                for(int c=0;c<256;++c)if(c&(1<<(index%8)))
                    expand[index/8][c][x]|=1<<j;
            }
        }
        for(int h=0;h<16;++h){
            int index=index_of(h*17,mask);
            for(int c=0;c<256;++c)if(c&(1<<(index%8)))
                small[index/8][c]|=1<<h;
        }
        std::map<Pattern,int> seen;
        for(int w=0;w<65536;++w){
            label[w]=-1;
            int fixed=(w&1)+((w>>5)&1)+((w>>10)&1)+((w>>15)&1);
            if(fixed!=2)continue;
            int counts[4]{}, ids[4]={-1,-1,-1,-1},next=0;Pattern p{};
            for(int x=0;x<16;++x){
                int shift=((x&3)<<2)|(x>>2);
                int v=((w>>x)&1)|(((w>>shift)&1)<<1);
                ++counts[v];if(ids[v]<0)ids[v]=next++;p[x]=ids[v];
            }
            if(*std::max_element(counts,counts+4)!=4)continue;
            auto [it,fresh]=seen.emplace(p,int(patterns.size()));
            if(fresh)patterns.push_back(p);
            label[w]=it->second;
        }
    }
    void add(U32 w,std::map<Pattern,std::vector<Nibbles>>& groups)const{
        int c0=w&255,c1=(w>>8)&255,c2=(w>>16)&255,c3=w>>24;
        int short_word=small[0][c0]|small[1][c1]|small[2][c2]|small[3][c3];
        int k=label[short_word];if(k<0)return;
        Nibbles q;for(int x=0;x<256;++x)
            q[x]=expand[0][c0][x]|expand[1][c1][x]|expand[2][c2][x]|expand[3][c3][x];
        int counts[16]{};
        for(int v:q)if(++counts[v]>16)return;
        groups[patterns[k]].push_back(q);
    }
};
bool short_bijection(const Pattern&a,const Pattern&b){
    bool seen[16]{};for(int i=0;i<16;++i){
        int v=a[i]*4+b[i];if(seen[v])return false;seen[v]=true;
    }return true;
}
// Each row contains 16 inputs having the same first projection. The joint
// map is bijective iff the other raw projection takes 16 distinct values on each row.
using Fibers=std::array<std::array<U8,16>,16>;
Fibers fibers_of(const Nibbles&a){
    Fibers f;int n[16]{};for(int x=0;x<256;++x)f[a[x]][n[a[x]]++]=x;return f;
}
bool full_bijection(const Fibers&f,const Nibbles&b){
    for(auto& row:f){
        unsigned used=0;for(int x:row){unsigned mask=1u<<b[x];if(used&mask)return false;used|=mask;}
    }return true;
}
bool at_most(const Nibbles&a,const Nibbles&b,int limit){
    Nibbles s;for(int x=0;x<256;++x)s[x]=(a[x]<<4)|b[x];
    // DDT rows use all input differences, with one representative of each unordered input pair.
    for(int weight=1;weight<=8;++weight)for(unsigned d=1;d<256;++d){
        if(std::popcount(d)!=weight)continue;
        unsigned pivot=d&-d;U8 count[256]{};
        for(unsigned start=0;start<256;start+=2*pivot)for(unsigned x=start;x<start+pivot;++x)
            if(++count[s[x]^s[x^d]]>limit/2)return false;
    }return true;
}
int main(int argc,char** argv){
    if(argc!=2)return 1;
    std::ifstream file(argv[1],std::ios::binary);if(!file)return 2;
    std::vector<U32> words;U32 rec[2];
    while(file.read(reinterpret_cast<char*>(rec),8))if(rec[1]<=115200 && std::popcount(rec[0])==16)
        words.push_back(std::min(rec[0],~rec[0]));
    std::sort(words.begin(),words.end());words.erase(std::unique(words.begin(),words.end()),words.end());
    std::map<Pattern,std::vector<Nibbles>> groups;
    for(unsigned mask=0;mask<256;++mask){
        if(std::popcount(mask)!=5 || rotate(mask,2)>int(mask) || rotate(mask,4)>int(mask) || rotate(mask,6)>int(mask))continue;
        Projector project(mask);for(auto w:words)project.add(w,groups);
        size_t raw=0;for(auto& part:groups)raw+=part.second.size();
        std::printf("largest support %02x complete, raw projections %zu\n",mask,raw);std::fflush(stdout);
    }
    std::printf("normalized words %zu, restricted partitions %zu\n",words.size(),groups.size());
    std::vector<U32>().swap(words);
    Count pairs=0, bijections=0, passing=0;unsigned i=0;
    for(auto a=groups.begin();a!=groups.end();++a){
        std::vector<Fibers> left;left.reserve(a->second.size());
        for(auto& q:a->second)left.push_back(fibers_of(q));
        for(auto b=std::next(a);b!=groups.end();++b){
            if(!short_bijection(a->first,b->first))continue;
            pairs+=Count(left.size())*b->second.size();
            for(size_t n=0;n<left.size();++n)for(auto& raw:b->second){
                if(!full_bijection(left[n],raw))continue;
                ++bijections;if(at_most(a->second[n],raw,42))++passing;
            }
        }
        if(++i%100==0){std::printf("restricted groups %u/%zu, bijections %llu, DU<=42 %llu\n",i,groups.size(),(unsigned long long)bijections,(unsigned long long)passing);std::fflush(stdout);}
    }
    std::printf("COMPLETE raw pairs=%llu raw bijective pairs=%llu DU<=42=%llu\n",(unsigned long long)pairs,(unsigned long long)bijections,(unsigned long long)passing);
    return passing?3:0;
}
