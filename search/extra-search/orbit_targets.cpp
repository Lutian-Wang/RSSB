#define main joint_search_main
#include "joint.cpp"
#undef main
struct Candidate{int hd;double key;Table8 s;};
int main(int argc,char**argv){
    if(argc!=3)return 1;orbits();ifstream input(argv[1]);string tag;input>>tag;Table8 original;for(auto& x:original){int a;input>>a;x=a;}
    if(!invol(original))return 2;
    array<Bits,2> base=words(original);
    vector<Candidate> keep;set<Table8> seen;long long proposed=0,passed_du=0,full=0;Random ran(99172);
    auto inspect=[&](const Table8& s){
        ++proposed;if(!primitive(s))return;auto w=words(s);int hd0=dist(w[0],base[0]),hd1=dist(w[1],base[1]);
        int hd=hd0+hd1;if(!hd||hd>20)return;
        for(int a:repr){int counts[256]{};int k=a&-a;for(int z=0;z<256;z+=2*k)for(int x=z;x<z+k;++x)
            if(++counts[s[x]^s[x^a]]>3)return;}++passed_du;
        for(int u:repr){int a[256];for(int x=0;x<256;++x)a[x]=1-2*(popcount(unsigned(u&s[x]))&1);
            fwht(a);for(int v:a)if(abs(v)>56)return;}
        if(degree7(s)!=7)return;
        if(!seen.insert(s).second)return;++full;
        double rank=hd+.5*max(hd0,hd1)+ran.real()*.8;
        keep.push_back({hd,rank,s});sort(keep.begin(),keep.end(),[](auto&a,auto&b){return a.key<b.key;});
        if(keep.size()>64)keep.pop_back();
    };
    for(int len:{1,2,4})for(int a:orb[len])for(int b:orb[len])if(a<=b){
        vector<int> reps={a,b};for(int w:{original[a],original[b]}){
            int mn=w;for(int j=1;j<len;++j)mn=min(mn,rotl8(w,2*j));reps.push_back(mn);}
        sort(reps.begin(),reps.end());reps.erase(unique(reps.begin(),reps.end()),reps.end());
        Table8 s=original;
        auto enumerate=[&](auto&& self,int mask)->void{
            if(!mask){inspect(s);return;}
            int i=countr_zero(unsigned(mask));mask^=1<<i;int x=reps[i];
            for(int off=0;off<len;++off)if((2*off)%len==0){
                for(int k=0;k<len;++k)s[rotl8(x,2*k)]=rotl8(x,2*(k+off));self(self,mask);}
            for(int j=i+1;j<int(reps.size());++j)if(mask>>j&1)for(int off=0;off<len;++off){
                int y=reps[j];for(int k=0;k<len;++k){int p=rotl8(x,2*k),q=rotl8(y,2*(k+off));s[p]=q;s[q]=p;}
                self(self,mask^(1<<j));
            }
        };
        enumerate(enumerate,(1<<reps.size())-1);
    }
    ofstream out(argv[2]);for(auto& c:keep){out<<c.hd;for(int v:c.s)out<<" "<<v;out<<"\n";}
    cout<<"COMPLETE rematchings="<<proposed<<" passed_du="<<passed_du<<" distinct_crypto_targets="<<full<<" retained="<<keep.size()<<endl;return 0;
}
