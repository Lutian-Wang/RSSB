#include "fixed.hpp"
int main(int argc,char** argv){
    if(argc!=11){cerr<<"fit lib budget_fs shape tt seed start count iters warm-or-dash result\n";return 2;}
    if(!lib.load(argv[1]))return 3;
    const int bound=atoi(argv[2]),start=atoi(argv[6]),count=atoi(argv[7]),steps=atoi(argv[8]);
    string shape=argv[3],word=argv[4],warm=argv[9];Bits target=tt_string(word);
    LeafPool pool(leftover(bound,shape));vector<double> probs(1024*257);
    for(int i=0;i<1024;++i){double temp=3.0*pow(.02,i/1023.0);
        for(int j=0;j<=256;++j)probs[i*257+j]=exp(-j/temp);}
    for(int r=start;r<start+count;++r){
        Random rng(strtoull(argv[5],nullptr,10)+r*0x9e3779b97f4a7c15ull);
        Fixed t(pool,shape,rng);
        if(warm!="-" && r%4!=3){
            ifstream in(warm);string tmp;getline(in,tmp);in>>tmp;t.read_node(in,0,rng,false);
        }
        int h=dist(t.n[0].b,target),best=h;int i=0;
        for(;i<steps&&h!=0;++i){
            int id=t.leaves[rng.pick(t.leaves.size())],h2;
            int k=t.propose(id,target,rng,h2);
            if(h2<=h||rng.real()<probs[(int)((int64_t(i)*1024)/steps)*257+h2-h]){
                if(k!=t.n[id].key)t.set(id,k);h=h2;best=min(best,h);
            }
        }
        if(h!=dist(t.n[0].b,target))return 4;
        cout<<r<<" "<<best<<" "<<i<<endl;
        if(h==0){ofstream out(argv[10]);out<<"TT "<<word<<"\nC ";t.write(out);out<<"\n";return 0;}
    }return 0;
}
