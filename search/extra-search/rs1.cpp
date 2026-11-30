#include "shortlib.hpp"
#include <set>
struct Orbit{int x,len,number;array<B,8> ix;};
int main(int argc,char**argv){
    if(argc!=4)return 1;Lib lib;lib.load(argv[1]);int n=atoi(argv[2]),N=1<<n;FILE* out=fopen(argv[3],"w");if(!out)return 2;
    vector<Orbit> orbits;int oid[256],sz[256];int classes=0,raw=0,allmin=999,invmin=999;
    map<tuple<int,int,int,int>,int> saved;map<string,int> invtables;
    for(int x=0;x<N;++x){int m=x,l=1;while(rotate_n(x,l,n)!=x)++l;
        for(int j=1;j<l;++j)m=min(m,rotate_n(x,j,n));sz[x]=l;
        if(m==x){oid[x]=orbits.size();orbits.push_back({x,l,oid[x],{}});}else oid[x]=oid[m];}
    sort(orbits.begin(),orbits.end(),[](const auto&a,const auto&b){return a.len<b.len;});
    for(int mask=0;mask<N;++mask){
        if(popcount(unsigned(mask))!=5)continue;bool canonical=true;
        for(int j=1;j<n;++j)if(rotate_n(mask,j,n)<mask)canonical=false;if(!canonical)continue;
        ++classes;for(auto& o:orbits)for(int j=0;j<n;++j)o.ix[j]=index_n(rotate_n(o.x,-j,n),mask);
        for(auto& e:lib.v){
            if(!(e.word>>31))continue;
            uint64_t used=0;int outputs[36],k=0;
            for(auto& o:orbits){int y=0;for(int j=0;j<n;++j)y|=((e.word>>o.ix[j])&1)<<j;
                if(sz[y]!=o.len || (used>>oid[y]&1))break;used|=1ull<<oid[y];outputs[k++]=y;}
            if(k!=int(orbits.size()))continue;++raw;
            B base[256],s[256];for(int i=0;i<k;++i)for(int j=0;j<orbits[i].len;++j)
                base[rotate_n(orbits[i].x,j,n)]=rotate_n(outputs[i],j,n);
            auto m=check_n(base,n);allmin=min(allmin,m.du);
            for(int p=0;p<2;++p)if(e.t[p]<=cap)for(int j=0;j<n;++j){
                int fp=0;bool inv=true;for(int x=0;x<N;++x)s[x]=rotate_n(base[x],j,n)^(p?(N-1):0);
                for(int x=0;x<N;++x){inv&=s[s[x]]==x;fp+=s[x]==x;}
                if(inv){string key((char*)s,N);auto [it,newkey]=invtables.emplace(key,e.t[p]);
                    it->second=min(it->second,e.t[p]);invmin=min(invmin,m.du);}
                auto key=tuple{int(inv),m.du,m.lin,m.deg};if(saved.count(key)&&saved[key]<=e.t[p])continue;
                saved[key]=e.t[p];fprintf(out,"%d 1 %d %d %d %d %d %d %d %u %d",n,int(inv),m.du,m.lin,m.deg,fp,e.t[p],mask,p?~e.word:e.word,j);
                for(int x=0;x<N;++x)fprintf(out," %d",s[x]);fprintf(out,"\n");
            }
        }printf("support %d complete\n",mask);fflush(stdout);
    }
    fclose(out);printf("COMPLETE n=%d support_classes=%d normalized_bijective_records=%d actual_distinct_involutions=%zu min_DU=%d min_involutive_DU=%d\n",n,classes,raw,invtables.size(),allmin,invmin);
}
