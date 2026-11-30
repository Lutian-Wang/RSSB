#include "shortlib.hpp"
#include <unordered_map>
#include <set>
struct Or{int x,len;array<B,7> ix{};};
int main(int argc,char**argv){
    if(argc!=4)return 1;Lib lib;lib.load(argv[1]);int n=atoi(argv[2]),N=1<<n;FILE*out=fopen(argv[3],"w");
    vector<Or> orbits;int idx[128]{},len[128]{};
    for(int x=0;x<N;++x){int m=x,k=1;while(rotate_n(x,k,n)!=x)++k;len[x]=k;
        for(int j=1;j<k;++j)m=min(m,rotate_n(x,j,n));
        if(m==x){idx[x]=orbits.size();orbits.push_back({x,k,{}});}else idx[x]=idx[m];}
    sort(orbits.begin(),orbits.end(),[](auto a,auto b){return a.len<b.len;});
    array<int,6> pi{0,1,2,3,4,5};vector<array<int,128>> perm;
    do{array<int,128> a{};for(int x=0;x<N;++x)for(int j=0;j<n;++j)a[x]|=((x>>j)&1)<<pi[j];
        perm.push_back(a);}while(next_permutation(pi.begin(),pi.begin()+n));
    map<tuple<int,int,int,int>,int> best;
    unsigned long long accepted=0,tests=0,scored=0;
    for(int m=0;m<N;++m){
        if(popcount(unsigned(m))!=5)continue;bool ok=true;for(int j=1;j<n;++j)if(rotate_n(m,j,n)<m)ok=false;if(!ok)continue;
        for(auto&o:orbits)for(int j=0;j<n;++j)o.ix[j]=index_n(rotate_n(o.x,-j,n),m);
        for(auto&e:lib.v){
            if(!(e.word>>31))continue;uint64_t seen=0;int yy[32],k=0;
            for(auto&o:orbits){int y=0;for(int j=0;j<n;++j)y|=((e.word>>o.ix[j])&1)<<j;
                if(len[y]!=o.len||(seen>>idx[y]&1))break;seen|=1ull<<idx[y];yy[k++]=y;}
            if(k!=int(orbits.size()))continue;
            array<B,128> base{},raw{},s{};for(int i=0;i<k;++i)for(int j=0;j<orbits[i].len;++j)base[rotate_n(orbits[i].x,j,n)]=rotate_n(yy[i],j,n);
            int du=0;for(auto&o:orbits){if(!o.x)continue;int c[128]{};for(int x=0;x<N;++x)du=max(du,++c[base[x]^base[x^o.x]]);
                if(du>8)break;}if(du>8)continue;++accepted;
            auto meta=check_n(base.data(),n);if(meta.lin>(n==5?16:32))continue;
            for(const auto& p:perm){
                for(int x=0;x<N;++x)raw[x]=p[base[x]];
                for(int c=0;c<N;++c)if(raw[c]==c){++tests;bool inv=true;for(int x=0;x<N;++x)if((raw[raw[x]^c]^c)!=x){inv=false;break;}if(!inv)continue;
                    for(int a=0;a<N;++a){for(int x=0;x<N;++x)s[x]=raw[x^a]^c^a;
                        int r=n;for(int rr=1;rr<n;++rr){if(n%rr)continue;bool pass=true;
                            for(int x=0;x<N;++x)if(s[rotate_n(x,rr,n)]!=rotate_n(s[x],rr,n)){pass=false;break;}
                            if(pass){r=rr;break;}}
                        if(n==6 && r!=2 && r!=3)continue;++scored;
                        int times[6],masks[6];W words[6];int fs=0;
                        for(int j=0;j<n;++j){int orig=countr_zero(unsigned(p[1<<j]));int mask=rotate_n(m,j,n);W word=0;
                            for(int x=0;x<N;++x)if(s[x]>>orig&1)word|=1u<<index_n(x,mask);
                            masks[orig]=mask;words[orig]=word;times[orig]=lib.time(word);fs=max(fs,times[orig]);}
                        if(fs>cap)continue;auto key=tuple{r,du,meta.lin,meta.deg};
                        if(best.count(key)&&best[key]<=fs)continue;best[key]=fs;int fp=0;for(int x=0;x<N;++x)fp+=s[x]==x;
                        fprintf(out,"%d %d %d %d %d %d %d",n,r,du,meta.lin,meta.deg,fp,fs);
                        for(int j=0;j<n;++j)fprintf(out," %d %u %d",masks[j],words[j],times[j]);
                        for(int x=0;x<N;++x)fprintf(out," %d",s[x]);fputs("\n",out);fflush(out);
                    }
                }
            }
        }
    }
    printf("COMPLETE n=%d rssb_DU_le8=%llu possible_translations=%llu involutive_translates_scored=%llu classes=%zu\n",n,accepted,tests,scored,best.size());
}
