#include "shortlib.hpp"
#include <fstream>
#include <sstream>
#include <random>
using T5=array<B,32>;
Lib libs;
int startidx[65537],cl[5],lookups=0;
int fastest(W w){int p=w&1;W t=p?~w:w,bin=t>>16;
    auto lo=libs.v.begin()+startidx[bin],hi=libs.v.begin()+startidx[bin+1];
    auto v=lower_bound(lo,hi,t,[](const Entry& e,W f){return e.word<f;});return v!=hi&&v->word==t?v->t[p]:INF;}
W masks[5];
mt19937_64 r5(1917814);vector<T5> samples;int limitT[2]={110471,110471};FILE* hits;
void change5(T5& s){
    int a=r5()%32,b=r5()%32;vector<int> set={a,b,s[a],s[b]};sort(set.begin(),set.end());set.erase(unique(set.begin(),set.end()),set.end());shuffle(set.begin(),set.end(),r5);
    while(!set.empty()){int x=set.back();set.pop_back();if(set.empty()||(r5()%5==0))s[x]=x;
        else{int y=set.back();set.pop_back();s[x]=y;s[y]=x;}}
}
int crypto5(const T5& s,int L){
    int cost=0;
    for(int a=1;a<32;++a){int ct[32]{};for(int x=0;x<32;++x)if(x<(x^a))++ct[s[x]^s[x^a]];for(int c:ct)if(c>2)cost+=10*(c-2)*(c-2);}
    for(int u=1;u<32;++u){int w[32];for(int x=0;x<32;++x)w[x]=1-2*(popcount(unsigned(s[x]&u))%2);
        for(int h=1;h<32;h*=2)for(int a=0;a<32;a+=2*h)for(int j=a;j<a+h;++j){int v=w[j],q=w[j+h];w[j]=v+q;w[j+h]=v-q;}
        for(int v:w)if(abs(v)>L)cost+=(abs(v)-L)*(abs(v)-L)/4;}
    return cost;
}
void try_basis(const T5& s,int L){
    int map[32]{},inv[32]{},f[32];W coord[5][32]{};
    for(int x=1;x<32;++x){map[x]=map[x&(x-1)]^cl[countr_zero(unsigned(x))];inv[map[x]]=x;}
    for(int x=0;x<32;++x){f[x]=inv[s[map[x]]];for(int j=0;j<5;++j)coord[j][0]|=W(f[x]>>j&1)<<x;}
    int threshold=L<=12?max(limitT[0],limitT[1]):limitT[0];
    for(int j=0;j<5;++j)for(int a=1;a<32;++a){int b=countr_zero(unsigned(a)),k=1<<b;W w=coord[j][a&(a-1)];
        coord[j][a]=((w&masks[b])>>k)|((w&~masks[b])<<k);}
    for(int a=0;a<32;++a){int fs=0;
        for(int j=0;j<5&&fs<threshold;++j){W w=(a>>j&1)?~coord[j][a]:coord[j][a];fs=max(fs,fastest(w));}
        if(fs>=threshold)continue;
        T5 v;for(int x=0;x<32;++x)v[x]=f[x^a]^a;auto m=check_n(v.data(),5);if(!m.inv||m.du>4||m.lin!=L)abort();
        for(int i=0;i<2;++i)if(fs<limitT[i]&&m.lin<=16-i*4){limitT[i]=fs;fprintf(hits,"HIT 5 4 %d %d %d %d %d %d",16-i*4,fs,m.du,m.lin,m.deg,m.fp);
            for(int y:v)fprintf(hits," %d",y);fputs("\n",hits);fflush(hits);}
        threshold=L<=12?max(limitT[0],limitT[1]):limitT[0];
    }
}
void bases(const T5& s,int L,int d,int next,W span){
    if(d==5){try_basis(s,L);return;}
    for(int a=next;a<32;++a)if(!(span>>a&1)){W v=span;for(W q=span;q;q&=q-1)v|=W(1)<<(countr_zero(q)^a);
        cl[d]=a;bases(s,L,d+1,a+1,v);}
}
int main(int argc,char**argv){
    if(argc!=5)return 1;libs.load(argv[1]);int j=0;
    for(int i=0;i<=65536;++i){while(j<int(libs.v.size())&&int(libs.v[j].word>>16)<i)++j;startidx[i]=j;}
    for(int k=0;k<5;++k)for(int x=0;x<32;++x)if((x>>k)&1)masks[k]|=1u<<x;
    hits=fopen(argv[2],"w");T5 s{};
    ifstream in(argv[3]);string line;while(getline(in,line)){istringstream st(line);vector<long long> nums;long long num;while(st>>num)nums.push_back(num);
        if(nums.size()<32||nums[2]!=1||nums[3]!=4||nums[4]>16)continue;
        for(int j=0;j<32;++j)s[j]=nums[nums.size()-32+j];samples.push_back(s);}
    int rounds=atoi(argv[4]);
    for(int t=0;t<rounds;++t){
        int bound=(t%3==0?16:12);int cost=crypto5(s,bound);
        if(t<int(samples.size()))s=samples[t];
        else{bool reached=false;for(int step=0;step<300000;++step){
            auto next=s;change5(next);int c=crypto5(next,bound);double temp=1.2+10.*(1.-double(step%2500)/2500);
            if(c<=cost||generate_canonical<double,40>(r5)<exp((cost-c)/temp)){s=next;cost=c;}
            if(!c&&step>100){s=next;reached=true;break;}}
            if(!reached)continue;
        }
        auto m=check_n(s.data(),5);if(m.inv&&m.du<=4&&m.lin<=16)bases(s,m.lin,0,1,1);
        printf("map %d/%d class %d,%d best %d,%d\n",t+1,rounds,m.du,m.lin,limitT[0],limitT[1]);fflush(stdout);
    }
    printf("COMPLETE best %d %d\n",limitT[0],limitT[1]);fclose(hits);
}
