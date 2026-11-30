// Enumerate actual affine conjugates of inversion and classify all possible
// affine involutions in its affine equivalence class, in dimension five.
#include "shortlib.hpp"
#include <fstream>
#include <unordered_map>
using Truths=array<W,5>;
W swapped(W f,int i){
    static constexpr W masks[]={0x22222222u,0x0c0c0c0cu,0x00f000f0u,0x0000ff00u};
    int sh=1<<i;W t=((f>>sh)^f)&masks[i];return f^t^(t<<sh);
}
int gf5(int a,int b){int r=0;for(;b;b>>=1){if(b&1)r^=a;a<<=1;if(a&32)a^=37;}return r;}
int fi[32],basis[5],adj[119];
W canonical5(W f){W m=f;for(int j:adj){f=swapped(f,j);m=min(f,m);}return m;}
void init_swaps(){
    int p[]={0,1,2,3,4},d[]={-1,-1,-1,-1,-1},n=0;
    for(;;){int i=-1;for(int k=0;k<5;++k){int v=k+d[p[k]];
        if(v>=0&&v<5&&p[k]>p[v]&&(i<0||p[k]>p[i]))i=k;}
        if(i<0)break;int v=p[i],j=i+d[v];adj[n++]=min(i,j);swap(p[i],p[j]);for(int k=v+1;k<5;++k)d[k]*=-1;}
    if(n!=119)abort();
}
unsigned long long affine_maps=0;int valid_maps=0;
void affine(int k,int used,int mp[32]){
    if(k==5){
        for(int a=0;a<32;++a){++affine_maps;bool ok=true;
            for(int x=0;x<32&&ok;++x){int y=fi[mp[x]^a];ok=fi[mp[y]^a]==x;}
            if(ok){++valid_maps;int c=mp[1];if(a!=0)abort();
                for(int x=0;x<32;++x)if(mp[x]!=gf5(c,x))abort();}
        }return;
    }
    for(int b=1;b<32;++b)if(!(W(used)>>b&1)){W mask=used;
        for(int i=0;i<(1<<k);++i){int v=mp[i]^b;mp[i+(1<<k)]=v;mask|=1u<<v;}
        affine(k+1,mask,mp);}
}
unordered_map<W,W> cache;map<W,int> classes;FILE* tuples;
int all_bases=0,used_bases=0,a_count=0;
void generate_bases(int k,int next,W used){
    if(k<5){for(int b=next;b<32;++b)if(!(used>>b&1)){W mask=used;
        for(W r=used;r;r&=r-1)mask|=1u<<(b^countr_zero(r));
        basis[k]=b;generate_bases(k+1,b+1,mask);}return;}
    ++all_bases;
    array<int,5> b,orig;copy(basis,basis+5,b.begin());orig=b;
    for(int i=1;i<5;++i){for(int& x:b)x=gf5(x,x);sort(b.begin(),b.end());if(b<orig)return;}
    ++used_bases;
    int fw[32]{},bw[32]{},s[32];
    for(int x=1;x<32;++x){fw[x]=fw[x&(x-1)]^basis[countr_zero(unsigned(x))];bw[fw[x]]=x;}
    for(int x=0;x<32;++x)s[x]=bw[fi[fw[x]]];
    for(int a=0;a<32;++a){++a_count;Truths col{};
        for(int x=0;x<32;++x){int y=s[x^a]^a;for(int j=0;j<5;++j)col[j]|=W((y>>j)&1)<<x;}
        for(auto& f:col){
            auto it=cache.find(f);
            if(it==cache.end()){W rep=canonical5(f);it=cache.emplace(f,rep).first;}
            f=it->second;classes.try_emplace(f,0);
        }
        W row[7];for(int i=0;i<5;++i)row[i]=col[i];row[5]=a;
        row[6]=0;for(int i=0;i<5;++i)row[6]|=W(basis[i])<<(5*i);
        fwrite(row,4,7,tuples);
    }
}
int main(int argc,char**argv){
    if(argc!=3)return 1;for(int x=1;x<32;++x)for(int y=1;y<32;++y)if(gf5(x,y)==1)fi[x]=y;
    init_swaps();int mp[32]{};affine(0,1,mp);
    printf("complete affine maps %llu with (inv o D)^2=id: %d, all D(x)=c*x\n",affine_maps,valid_maps);
    if(affine_maps!=319979520||valid_maps!=31)return 2;
    tuples=fopen(argv[1],"wb");if(!tuples)return 3;generate_bases(0,1,1);fclose(tuples);
    FILE* words=fopen(argv[2],"wb");if(!words)return 3;
    for(auto [w,k]:classes)fwrite(&w,4,1,words);fclose(words);
    printf("bases %d Frobenius orbit minima %d translated conjugates %d oriented coordinate orbits %zu\n",all_bases,used_bases,a_count,classes.size());
    return 0;
}
