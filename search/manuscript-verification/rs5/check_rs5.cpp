// Independent check of the 8-bit, at-most-five-input enumeration.
// Input: little-endian (uint32 truth table, uint32 latency in fs) library records.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <vector>

using Word = std::uint32_t;
using Byte = std::uint8_t;

unsigned rotate(unsigned value, unsigned k) {
    k %= 8;
    return ((value << k) | (value >> ((8-k)%8))) & 255;
}

struct Orbit {
    unsigned representative, size;
    std::array<Byte,8> indices{};
};

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    FILE* file = std::fopen(argv[1],"rb");
    if (!file) return 1;
    std::vector<Word> functions;
    std::array<Word,2> record;
    unsigned records=0, max_delay=0;
    while (std::fread(record.data(),sizeof(Word),2,file)==2) {
        ++records;
        max_delay=std::max(max_delay,record[1]);
        if (record[1]>115200 || std::popcount(record[0])!=16) continue;
        functions.push_back((record[0]&1)?~record[0]:record[0]);
    }
    std::fclose(file);
    if (records!=28126395 || max_delay>115200) return 2;
    std::sort(functions.begin(),functions.end());
    functions.erase(std::unique(functions.begin(),functions.end()),functions.end());

    std::array<unsigned,256> rep{}, size{}, number{};
    std::vector<Orbit> orbits;
    for (unsigned x=0;x<256;++x) {
        unsigned least=x, length=1;
        while (rotate(x,length)!=x) ++length;
        for (unsigned k=1;k<length;++k) least=std::min(least,rotate(x,k));
        rep[x]=least;
        size[x]=length;
        if (x==least) { number[x]=static_cast<unsigned>(orbits.size()); orbits.push_back({x,length,{}}); }
        else number[x]=number[least];
    }
    std::sort(orbits.begin(),orbits.end(),[](auto a,auto b){return a.size<b.size;});
    std::array<unsigned,257> histogram{},exact5{};
    unsigned supports=0, bijections=0;
    for (unsigned support=0;support<256;++support) {
        if (std::popcount(support)!=5 || rep[support]!=support) continue;
        ++supports;
        std::array<unsigned,5> pins{};
        unsigned p=0;
        for (unsigned i=0;i<8;++i) if ((support>>i)&1) pins[p++]=i;
        for (auto& orbit:orbits) {
            for (unsigned i=0;i<8;++i) {
                unsigned x=rotate(orbit.representative,(8-i)%8), local=0;
                for (unsigned j=0;j<5;++j) local|=((x>>pins[j])&1)<<j;
                orbit.indices[i]=static_cast<Byte>(local);
            }
        }
        for (Word f:functions) {
            // Normalization fixes 00 -> 00, hence a permutation must fix FF as well.
            if (!(f>>31)) continue;
            std::uint64_t used=0;
            std::array<Byte,36> outputs;
            unsigned n=0;
            for (const auto& orbit:orbits) {
                unsigned y=0;
                for (unsigned i=0;i<8;++i) y|=((f>>orbit.indices[i])&1)<<i;
                std::uint64_t flag=std::uint64_t{1}<<number[y];
                if (size[y]!=orbit.size || (used&flag)) break;
                used|=flag;
                outputs[n++]=static_cast<Byte>(y);
            }
            if (n!=orbits.size()) continue;
            ++bijections;
            std::array<Byte,256> table{};
            for (unsigned j=0;j<n;++j)
                for (unsigned k=0;k<orbits[j].size;++k)
                    table[rotate(orbits[j].representative,k)]=static_cast<Byte>(rotate(outputs[j],k));
            unsigned du=0;
            for (unsigned d=1;d<256;++d) {
                std::array<unsigned,256> count{};
                for (unsigned x=0;x<256;++x) ++count[table[x]^table[x^d]];
                du=std::max(du,*std::max_element(count.begin(),count.end()));
            }
            ++histogram[du];
            unsigned essential=0;
            for (unsigned j=0;j<5;++j) {
                bool depends=false;
                for (unsigned x=0;x<32;++x)
                    if (((f>>x)^(f>>(x^(1u<<j))))&1) depends=true;
                essential+=depends;
            }
            if (essential==5) ++exact5[du];
        }
        std::printf("support %02x complete\n",support); std::fflush(stdout);
    }
    std::printf("records=%u maximum_record_fs=%u normalized_functions=%zu support_classes=%u bijective_pairs=%u\n",
                records,max_delay,functions.size(),supports,bijections);
    for (unsigned du=0;du<histogram.size();++du)
        if (histogram[du]) std::printf("DU=%u all=%u exactly_five=%u\n",du,histogram[du],exact5[du]);
    return 0;
}

