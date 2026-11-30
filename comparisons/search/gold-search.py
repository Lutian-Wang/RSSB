from auditlib import *
from itertools import combinations
from functools import lru_cache
from pathlib import Path
from auditlib import *
from itertools import combinations,permutations
from functools import lru_cache
def mul(a,b):
    s=0
    while b:
        if b&1:s^=a
        b>>=1;a<<=1
        if a&128:a^=131
    return s
cube=[mul(mul(x,x),x) for x in range(128)]
def norm_cube():
    for a in range(2,128):
        basis=[a]
        for _ in range(6):basis.append(mul(basis[-1],basis[-1]))
        if a!=min(basis):continue
        conv=[0]
        for b in basis:conv+= [x^b for x in conv]
        if len(set(conv))==128:yield a,[conv.index(cube[v]) for v in conv]
@lru_cache(None)
def leaf(terms):
    support=0
    for t in terms:support|=t
    ids=[i for i in range(7) if support>>i&1]
    if len(ids)>4:return None
    pins=(ids+[0]*4)[:4]
    h=0
    for x in range(16):
        xx=sum(((x>>i)&1)<<j for i,j in enumerate(ids))
        h|=(sum(xx&t==t for t in terms)%2)<<x
    return tuple(pins),h

# Choose a sparse cyclic coordinate and group its monomials into 4-input leaves.
candidates={}
for a,table in norm_cube():
 for mask in range(1,128):
    g=[(x&mask).bit_count()%2 for x in table]
    s=[sum(g[rot(x,(7-j)%7,7)]<<j for j in range(7)) for x in range(128)]
    if len(set(s))!=128:continue
    c=g[:]
    for j in range(7):
        for x in range(128):
            if x>>j&1:c[x]^=c[x^(1<<j)]
    terms=tuple(x for x in range(128) if c[x])
    candidates.setdefault(terms,(a,mask,s))
count=min(map(len,candidates));print('minimum terms',count,flush=True)
best=None
for terms,(a,mask,s) in candidates.items():
 if len(terms)!=count:continue
 groups=[]
 for i in range(1,1<<count):
    z=leaf(tuple(t for j,t in enumerate(terms) if i>>j&1))
    if z:groups.append((i,z))
 def partitions(rem,p):
    if not rem:
        yield p
    elif len(p)<4:
        for bits,z in groups:
            if (bits & -rem & rem) and bits&rem==bits:yield from partitions(rem^bits,p+[z])
 for group in partitions((1<<count)-1,[]):
    if len(group)>3:continue
    net=Net(7); vals=[net.lut(h,p) for p,h in group]
    while len(vals)>1:
        vals.sort(key=lambda v:net.t[v]); u,v,*vals=vals
        vals.append(net.lut(0x6666,[u,v,0,0]))
    t=net.t[vals[0]]
    if best is None or t<best[0]: best=(t,a,mask,terms,group,s)
assert best
t,a,mask,terms,group,s=best
net=Net(7);outs=[]
for j in range(7):
    vals=[net.lut(h,[(p+j)%7 for p in pins]) for pins,h in group]
    while len(vals)>1:
        vals.sort(key=lambda v:net.t[v]);u,v,*vals=vals
        vals.append(net.lut(0x6666,[u,v,j,j]))
    outs+=vals
assert net.evaluate(outs)==s and max(net.t[v] for v in outs)==t
print('gold7',t,terms,group,metrics(s))
net.save(D/'gold7-net.json',outs)
(D/'gold7-map.json').write_text(json.dumps(dict(polynomial=131,normal_element=a,output_mask=mask,anf=terms,leaves=group,mapping=s,delay_fs=t,properties=metrics(s))))
