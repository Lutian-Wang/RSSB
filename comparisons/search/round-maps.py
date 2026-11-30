from auditlib import *
from itertools import permutations
from functools import lru_cache
import runpy
b=runpy.run_path(str(D/'bilgin-check.py'));slp=b['slp'];B=b['B'];verify=b['verify'];xr=b['xr']
@lru_cache(None)
def options(code,m,j):
    tmp=Net(m); outs=slp(tmp,code,list(range(m)));s=tmp.evaluate(outs)
    rs=[]
    for perm in permutations(range(m)):
        h=sum(((s[sum((x>>i&1)<<y for i,y in enumerate(perm))]>>j)&1)<<x for x in range(16))
        rs.append((h,perm+(perm[0],)*(4-m)))
    return rs
def sub(net,code,pins):
    direct=slp(net,code,pins);m=len(pins)
    if m>4:return direct
    out=[]
    for j,v in enumerate(direct):
        alternatives=[v]+[net.lut(h,[pins[i] for i in p]) for h,p in options(code,m,j)]
        out.append(min(alternatives,key=net.t.__getitem__))
    return out
def trim(net,outs):
    keep=set(outs)
    for k in reversed(range(len(net.ops))):
        if net.n+k in keep:keep.update(net.ops[k][1:])
    t=Net(net.n);ids=dict(enumerate(range(net.n)))
    for k,(op,*args) in enumerate(net.ops):
        if net.n+k in keep:ids[net.n+k]=t.gate(op,*(ids[i] for i in args))
    return t,[ids[i] for i in outs]
def write(label,net,outs):
    net,outs=trim(net,outs);return verify(label,net,outs)
def do_rounds(n,kind):
    m=n//2;net=Net(n);L=list(range(m));R=list(range(m,n))
    F=B.c_3bit_x6 if n==6 else B.c_4bit_x3
    G=B.c_3bit_x6 if n==6 else B.c_4bit_ic13
    if kind=='feistel':
        for code in [F,G,F]:L,R=R,xr(net,L,sub(net,code,R))
        outs=R+L
    else:
        Z=xr(net,R,sub(net,F,L))
        outs=sub(net,G,Z)+sub(net,G,xr(net,L,Z))
    s=write(f'ref-{n}-{kind}',net,outs)
    assert s==json.loads((D/f'bdd-{n}-{kind}-map.json').read_text())['mapping']
for n,kind in [(6,'bridge'),(8,'bridge'),(8,'feistel')]:do_rounds(n,kind)

