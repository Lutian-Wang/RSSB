#pragma once
#include "core.hpp"
#include <chrono>
struct Entry{Gen g;Table q;};
struct Family{Table partition;std::vector<Entry> entries;std::map<std::array<unsigned short,4>,int> by_affine;};
struct Pool {
    std::map<Table,int> by_partition;
    std::vector<Family> families;
    long long seen=0,uniform=0;
    void add(Gen g) {
        if(g.fs>115200)return;
        ++seen;
        Table q{};std::array<Byte,16> count{};
        for(int x=0;x<256;++x){
            int y=0;
            for(int i=0;i<4;++i)y|=bit(g,turns[2*i][x])<<i;
            if(++count[y]>16)return;
            q[x]=Byte(y);
        }
        ++uniform;
        Table p;std::array<int,16> which;which.fill(-1);
        int next=0;std::array<int,16> values{};
        for(int x=0;x<256;++x){
            int& k=which[q[x]];if(k<0){k=next++;values[k]=q[x]^q[0];}
            p[x]=Byte(k);
        }
        auto [it,inserted]=by_partition.emplace(p,int(families.size()));
        if(inserted)families.push_back({p,{},{}});
        auto& fam=families[it->second];
        std::array<unsigned short,4> basis{};
        for(int i=0;i<4;++i)for(int k=0;k<16;++k)basis[i]|=unsigned((values[k]>>i)&1)<<k;
        int row=0;
        for(int col=0;col<16&&row<4;++col){
            int pivot=row;while(pivot<4&&!(basis[pivot]&(1u<<col)))++pivot;
            if(pivot==4)continue;
            std::swap(basis[pivot],basis[row]);
            for(int j=0;j<4;++j)if(j!=row&&(basis[j]&(1u<<col)))basis[j]^=basis[row];
            ++row;
        }
        auto [idx,fresh]=fam.by_affine.emplace(basis,int(fam.entries.size()));
        if(fresh)fam.entries.push_back({g,q});
        else if(g.fs<fam.entries[idx->second].g.fs)fam.entries[idx->second]={g,q};
    }
};
bool admissible_pair(const Table& a,const Table& b){
    std::array<unsigned short,16> seen{};
    for(int x=0;x<256;++x){
        unsigned short mark=1u<<b[x];auto& used=seen[a[x]];
        if(used&mark)return false;
        used|=mark;
    }
    return true;
}
