"""Replay the truth table, cryptographic properties and timing of each Table 7 circuit."""
from collections import Counter
from pathlib import Path
import csv,json

HERE=Path(__file__).resolve().parent
D=HERE/'witnesses'
DELAY={'INV':22048,'NAND2':27886,'NAND3':34767,'NAND4':44487,'NOR2':40650,'OAI21':32651,'OAI22':54596,'AND2':40171,'XNOR2':57604,'XOR2':73019}

def evaluate(design):
    n=design['inputs'];size=1<<n;whole=(1<<size)-1
    values=[sum(((x>>j)&1)<<x for x in range(size)) for j in range(n)]
    times=[0]*n
    for op,*pins in design['gates']:
        v=[values[p] for p in pins]
        if op=='INV':z=~v[0]
        elif op=='NOR2':z=~(v[0]|v[1])
        elif op=='OAI21':z=~((v[0]|v[1])&v[2])
        elif op=='OAI22':z=~((v[0]|v[1])&(v[2]|v[3]))
        elif op in ('XOR2','XNOR2'):
            z=v[0]^v[1]
            if op=='XNOR2':z=~z
        else:
            assert op in ('AND2','NAND2','NAND3','NAND4')
            z=whole
            for w in v:z&=w
            if op.startswith('NAND'):z=~z
        values.append(z&whole);times.append(max(times[p] for p in pins)+DELAY[op])
    out=design['outputs']
    table=[sum(((values[o]>>x)&1)<<j for j,o in enumerate(out)) for x in range(size)]
    return table,max(times[o] for o in out)

def properties(s):
    N=len(s);x=range(N);n=N.bit_length()-1
    assert len(set(s))==N
    du=max(max(Counter(s[v]^s[v^a] for v in x).values()) for a in range(1,N))
    L=0;deg=[]
    for m in range(1,N):
        a=[(v&m).bit_count()%2 for v in s];w=[1-2*v for v in a]
        for j in range(n):
            h=1<<j
            for k in range(0,N,2*h):
                for i in range(k,k+h):
                    a[i+h]^=a[i];u,v=w[i],w[i+h];w[i],w[i+h]=u+v,u-v
        L=max(L,max(map(abs,w)));deg.append(max(i.bit_count() for i in x if a[i]))
    return dict(du=du,L=L,dmin=min(deg),dmax=max(deg),invol=all(s[s[i]]==i for i in x))

def read(key):
    mapping=json.loads((D/(key+'-map.json')).read_text())
    s,t=evaluate(json.loads((D/(key+'-net.json')).read_text()))
    assert s==mapping['mapping'] and t==mapping['delay_fs'] and properties(s)==mapping['properties'],key
    return t,mapping['properties']

def main():
    seen={}
    with (HERE/'pairs.csv').open() as f:
        for row in csv.DictReader(f):
            for name in ('reference','ours'):
                key=row[name]
                if key not in seen:seen[key]=read(key)
                t,p=seen[key]
                assert t==int(row[name+'_fs']) and p['invol']==(row['involutive']=='Yes')
            ref=seen[row['reference']][1];own=seen[row['ours']][1]
            assert own['du']<=ref['du'] and own['L']<=ref['L'] and own['dmin']>=ref['dmin']
            assert int(row['delta_fs'])==seen[row['ours']][0]-seen[row['reference']][0]
            print('PASS',row['reference'],row['ours'],row['delta_fs'])
    print(len(seen),'distinct netlists verified')

if __name__=='__main__':main()

