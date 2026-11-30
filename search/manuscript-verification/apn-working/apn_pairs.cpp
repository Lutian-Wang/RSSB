#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <set>
#include <vector>
using Word=std::uint32_t;
using Spectrum=std::array<Word,4>;
using Profile=std::array<unsigned char,64>;
std::array<Word,32> characters;
std::vector<Word> functions;
std::vector<Spectrum> spectra;
std::set<Profile> pairs;
std::set<std::array<unsigned char,16>> marginals;
std::array<unsigned long long,6> counts{};
unsigned apn_hits=0;
unsigned product(unsigned a,unsigned b){
    unsigned y=0;
    while(b){if(b&1)y^=a; b>>=1; a<<=1; if(a&32)a^=0x25;}
    return y;
}
Spectrum spectrum(Word f){
    Spectrum s{};
    for(unsigned a=0;a<32;++a){
        unsigned v=std::abs(32-2*__builtin_popcount(f^characters[a]));
        if(v>12 || v%4) return {};
        s[v/4]|=Word{1}<<a;
    }
    return s;
}
std::array<unsigned char,16> marginal(const Spectrum& a,const Spectrum& b){
    std::array<unsigned char,16> p{};
    for(unsigned i=0;i<4;i++)for(unsigned j=0;j<4;j++)p[4*i+j]=__builtin_popcount(a[i]&b[j]);
    return p;
}
Profile profile(const Spectrum& a,const Spectrum& b,const Spectrum& c){
    Profile p{};
    for(unsigned i=0;i<4;i++)for(unsigned j=0;j<4;j++)for(unsigned k=0;k<4;k++)
        p[16*i+4*j+k]=__builtin_popcount(a[i]&b[j]&c[k]);
    return p;
}
bool compatible(unsigned i,unsigned j){
    if(!marginals.count(marginal(spectra[i],spectra[j])))return false;
    Word h=functions[i]^functions[j];
    if(__builtin_popcount(h)!=16)return false;
    auto s=spectrum(h);
    if(__builtin_popcount(s[3])!=1 || __builtin_popcount(s[0])!=6)return false;
    return pairs.count(profile(spectra[i],spectra[j],s));
}
bool is_apn(const std::vector<unsigned>& chosen){
    std::array<unsigned,32> y{}; Word seen=0;
    for(unsigned x=0;x<32;x++){
        for(auto i:chosen)y[x]=2*y[x]+((functions[i]>>x)&1);
        seen|=Word{1}<<y[x];
    }
    if(seen!=~Word{0})return false;
    for(unsigned a=1;a<32;a++){
        unsigned d[32]={};
        for(unsigned x=0;x<32;x++)if(++d[y[x]^y[x^a]]>2)return false;
    }
    return true;
}
void extend(std::vector<unsigned>& chosen,const std::vector<unsigned>& options){
    ++counts[chosen.size()];
    if(chosen.size()==5){if(is_apn(chosen))++apn_hits;return;}
    for(unsigned k=0;k<options.size();++k){
        auto i=options[k];
        std::vector<unsigned> next;
        if(chosen.size()<4){
            for(unsigned m=k+1;m<options.size();++m)
                if(compatible(i,options[m]))next.push_back(options[m]);
        }
        chosen.push_back(i);extend(chosen,next);chosen.pop_back();
    }
}
int main(){
    for(unsigned a=0;a<32;a++)for(unsigned x=0;x<32;x++)
        if(__builtin_parity(a&x))characters[a]|=Word{1}<<x;
    std::array<Word,32> ref{};
    for(unsigned x=0;x<32;x++){
        unsigned y=1;for(unsigned k=0;k<15;k++)y=product(y,x);
        for(unsigned b=1;b<32;b++)if(__builtin_parity(b&y))ref[b]|=Word{1}<<x;
    }
    for(unsigned i=1;i<32;i++)for(unsigned j=1;j<32;j++)if(i!=j){
        auto a=spectrum(ref[i]),b=spectrum(ref[j]),c=spectrum(ref[i^j]);
        pairs.insert(profile(a,b,c));marginals.insert(marginal(a,b));
    }
    std::ifstream input("work/apn_filtered.bin",std::ios::binary);
    Word f;
    while(input.read((char*)&f,sizeof(f))){functions.push_back(f);spectra.push_back(spectrum(f));}
    if(functions.size()!=45540 || !std::is_sorted(functions.begin(),functions.end()))return 1;
    std::vector<bool> seen(functions.size(),false);
    for(unsigned i=0;i<functions.size();i++){
        if(seen[i])continue;
        std::array<unsigned,5> p{0,1,2,3,4};
        do{
            Word rotated=0;
            for(unsigned x=0;x<32;x++)if((functions[i]>>x)&1){
                unsigned y=0;for(unsigned k=0;k<5;k++)y|=((x>>k)&1)<<p[k];
                rotated|=Word{1}<<y;
            }
            auto it=std::lower_bound(functions.begin(),functions.end(),rotated);
            if(it==functions.end()||*it!=rotated)return 2;
            seen[it-functions.begin()]=true;
        }while(std::next_permutation(p.begin(),p.end()));
        std::vector<unsigned> candidates;
        for(unsigned j=0;j<functions.size();j++)if(j!=i && compatible(i,j))candidates.push_back(j);
        std::vector<unsigned> chosen{i};extend(chosen,candidates);
    }
    std::printf("Distinct reference pair profiles: %zu\n",pairs.size());
    for(unsigned k=1;k<=5;k++)std::printf("%u-coordinate tuples tested: %llu\n",k,counts[k]);
    std::printf("Five-coordinate APN permutations: %u\n",apn_hits);
    return apn_hits!=0;
}
