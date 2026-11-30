// Enumerate balanced 4-input generators on all supports up to rotation (Section 4.1).
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

int rotate(int x,int k,int n){return ((x<<k)|(x>>(n-k)))&((1<<n)-1);}
int main(int argc,char**argv) {
    if(argc!=2){std::fprintf(stderr,"usage: enumerate_four_inputs lib_LN_c0.bin\n");return 1;}
    std::FILE* lib=std::fopen(argv[1],"rb");if(!lib)return 2;
    std::array<uint32_t,65536> cost;
    for(auto& v:cost) if(std::fread(&v,4,1,lib)!=1||std::fseek(lib,9,SEEK_CUR))return 2;
    std::fclose(lib);
    std::puts("n DU fs support_mask generator_word bijections_evaluated");
    for(int n=5;n<=8;n++){
        int N=1<<n,bestDu=N+1,bestTime=1000000,bestSupport=0,bestWord=0,bijections=0;
        for(int mask=0;mask<N;mask++){
            if(std::popcount(unsigned(mask))!=4)continue;
            bool canonical=true;
            for(int k=1;k<n;k++)if(rotate(mask,k,n)<mask)canonical=false;
            if(!canonical)continue;
            std::array<std::array<int,8>,256> indices{};
            for(int x=0;x<N;x++)for(int j=0;j<n;j++){
                int pos=0;
                for(int b=0;b<n;b++)if(mask>>b&1)indices[x][j]|=((x>>((b+j)%n))&1)<<pos++;
            }
            for(int h=0;h<65536;h++){
                if(std::popcount(unsigned(h))!=8)continue;
                std::array<int,256> s{};std::array<bool,256> seen{};
                bool bijective=true;
                for(int x=0;x<N;x++){
                    for(int j=0;j<n;j++)s[x]|=((h>>indices[x][j])&1)<<j;
                    if(seen[s[x]]){bijective=false;break;}seen[s[x]]=true;
                }
                if(!bijective)continue;
                bijections++;
                int du=0;
                for(int a=1;a<N && du<=bestDu;a++){
                    std::array<int,256> count{};
                    for(int x=0;x<N;x++)du=std::max(du,++count[s[x]^s[x^a]]);
                }
                if(du<bestDu || (du==bestDu && int(cost[h])<bestTime)){
                    bestDu=du;bestTime=int(cost[h]);bestWord=h;bestSupport=mask;
                }
            }
        }
        std::printf("%d %d %d %02x %04x %d\n",n,bestDu,bestTime,bestSupport,bestWord,bijections);
    }
}
