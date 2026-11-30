// Replay Table 8 at widths 3 and 4 over the exact truth-table library.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

struct Goal { int du, linear, desired_degree, time = 1000000, found_degree = 0; std::array<int,16> witness{}; };
using Word = unsigned;
using Masks = std::array<Word,16>;

struct Search {
    int n, size, cap;
    Word full;
    std::array<int,65536> cost{}, degree{}, linear{};
    std::vector<Word> fast;
    std::vector<Goal> goals;
    Masks columns{};

    void prepare(const char* path) {
        std::FILE* file=std::fopen(path,"rb");
        if (!file) std::exit(2);
        for (unsigned h=0;h<65536;h++) {
            uint32_t t;
            if (std::fread(&t,4,1,file)!=1 || std::fseek(file,9,SEEK_CUR)) std::exit(2);
            cost[h]=int(t);
        }
        std::fclose(file);
        if (n==3) for (unsigned h=0;h<256;h++) cost[h]=cost[h|(h<<8)];
        Masks masks{};
        for (int a=0;a<size;a++) for (int x=0;x<size;x++)
            masks[a]|=Word(std::popcount(unsigned(a&x))%2)<<x;
        for (Word h=0;h<=full;h++) {
            if (!(h&1) && std::popcount(h)==size/2 && std::min(cost[h],cost[h^full])<=cap)
                fast.push_back(h);
            for (int a=0;a<size;a++)
                linear[h]=std::max(linear[h],std::abs(size-2*std::popcount(h^masks[a])));
            Word anf=h;
            for (int j=0;j<n;j++) anf^=(anf<<(1<<j))&masks[1<<j];
            for (int x=0;x<size;x++) if ((anf>>x)&1) degree[h]=std::max(degree[h],std::popcount(unsigned(x)));
        }
    }
    void score(const Masks& masks) {
        int d=n,l=0,du=0,t=0;
        std::array<int,16> s{};
        for (int j=0;j<n;j++) {
            Word h=columns[j];
            if (cost[h^full]<cost[h]) h^=full;
            t=std::max(t,cost[h]);
            for (int x=0;x<size;x++) s[x]|=((h>>x)&1)<<j;
        }
        for (int a=1;a<size;a++) {
            d=std::min(d,degree[masks[a]]);
            l=std::max(l,linear[masks[a]]);
            std::array<int,16> counts{};
            for (int x=0;x<size;x++) du=std::max(du,++counts[s[x]^s[x^a]]);
        }
        for (auto& g:goals) if (du<=g.du && l<=g.linear &&
                (t<g.time || (t==g.time && d==g.desired_degree && g.found_degree!=d))) {
            g.time=t; g.found_degree=d; g.witness=s;
        }
    }
    void visit(int k,size_t start,const Masks& previous) {
        if (k==n) { score(previous); return; }
        for (size_t i=start;i<fast.size();i++) {
            Word h=fast[i]; Masks next=previous;
            bool balanced=true;
            for (int j=0;j<(1<<k);j++) {
                Word component=previous[j]^h;
                if (std::popcount(component)!=size/2) { balanced=false; break; }
                next[(1<<k)|j]=component;
            }
            if (balanced) { columns[k]=h; visit(k+1,i+1,next); }
        }
    }
};
int main(int argc,char** argv) {
    if (argc!=2) { std::fprintf(stderr,"usage: enumerate_small lib_LN_c0.bin\n"); return 1; }
    std::puts("n U Lambda dmin fs truth_table_hex");
    for (int n:{3,4}) {
        static Search s;
        s.n=n;s.size=1<<n;s.full=(1u<<s.size)-1;s.cap=n==3?60537:82585;
        s.fast.clear();s.degree.fill(0);s.linear.fill(0);
        s.goals=n==3?std::vector<Goal>{{2,4,2}}:std::vector<Goal>{{4,8,3},{6,8,2},{8,16,1}};
        s.prepare(argv[1]);s.visit(0,0,{});
        for (const auto& g:s.goals) {
            if (g.time>s.cap || g.found_degree!=g.desired_degree) return 3;
            std::printf("%d %d %d %d %d ",n,g.du,g.linear,g.found_degree,g.time);
            for (int x=0;x<s.size;x++) std::printf("%02x",g.witness[x]);
            std::puts("");
        }
    }
}
