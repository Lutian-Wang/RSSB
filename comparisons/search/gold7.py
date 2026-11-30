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
    support=sum(set()) if not terms else 0
    for t in terms:support|=t
    ids=[i for i in range(7) if support>>i&1]
    if len(ids)>4:return None
    pins=(ids+[0]*4)[:4]
    h=0
    for x in range(16):
        xx=sum(((x>>i)&1)<<j for i,j in enumerate(ids))
        h|=(sum(xx&t==t for t in terms)%2)<<x
    return tuple(pins),h
best=None
for a,table in norm_cube():
 for mask in range(1,128):
    g=[(x&mask).bit_count()%2 for x in table]
    s=[sum(g[rot(x,(7-j)%7,7)]<<j for j in range(7)) for x in range(128)]
    if len(set(s))!=128:continue
    co=g[:]
    for i in range(7):
        for x in range(128):
            if x>>i&1:co[x]^=co[x^(1<<i)]
    terms=tuple(x for x,c in enumerate(co) if c)
    if len(terms)>9:continue
    # cover ANF with two exact library functions on at most four inputs each
    for split in range(1,1<<(len(terms)-1)):
        h1=leaf(tuple(v for i,v in enumerate(terms) if split>>i&1))
        h2=leaf(tuple(v for i,v in enumerate(terms) if not(split>>i&1)))
        if not h1 or not h2:continue
        for flips in range(4):
            pieces=[(pins,hh^(65535 if flips>>j&1 else 0)) for j,(pins,hh) in enumerate((h1,h2))]
            for reverse in (0,1):
                if reverse:pieces=pieces[::-1]
                xor=0x6666 if flips in (0,3) else 0x9999
                net=Net(7)
                v=[net.lut(hh,pins) for pins,hh in pieces]
                out=net.lut(xor,[*v,0,0])
                t=net.t[out]
                if best is None or t<best[0]:
                    best=(t,a,mask,terms,pieces,xor,s)
assert best
t,a,mask,terms,pieces,xor,s=best
net=Net(7);outs=[]
for j in range(7):
    v=[net.lut(hh,[(p+j)%7 for p in pins]) for pins,hh in pieces]
    outs.append(net.lut(xor,[*v,j,j]))
assert net.evaluate(outs)==s and max(net.t[v] for v in outs)==t
print('Gold7',t,a,mask,terms,pieces,hex(xor),metrics(s),len(net.ops))
net.save(D/'gold7-net.json',outs)
(D/'gold7-map.json').write_text(json.dumps(dict(polynomial=131,normal_element=a,output_mask=mask,anf=terms,leaves=pieces,combine=xor,mapping=s,delay_fs=t,properties=metrics(s))))
