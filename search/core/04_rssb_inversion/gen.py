#!/usr/bin/env python3
"""All rotation-symmetric S-boxes affine equivalent to the AES S-box (inversion in GF(2^8)):
S = C2 . N^-1 . Inv . N . C1 (+ optional complement of all inputs / all outputs), N = a normal basis,
C1, C2 invertible circulant matrices.  Output: one line per distinct generator f = S_0 (up to input rotation):
  id  c1  c2  ic  oc  256-char truth table        (c1, c2 = first rows as bytes; ic/oc = input/output complement)"""
import sys
def gmul(a,b):
    r=0
    while b:
        if b&1: r^=a
        a<<=1
        if a&0x100: a^=0x11B
        b>>=1
    return r
INV=[0]*256
for x in range(1,256):
    for y in range(1,256):
        if gmul(x,y)==1: INV[x]=y
def rank(v):
    v=list(v); r=0
    for b in range(8):
        p=next((i for i in range(r,len(v)) if v[i]>>b&1),None)
        if p is None: continue
        v[r],v[p]=v[p],v[r]
        for i in range(len(v)):
            if i!=r and v[i]>>b&1: v[i]^=v[r]
        r+=1
    return r
beta=next(b for b in range(1,256) if rank([pow_ for pow_ in (lambda b:[b]+[0]*0)(b)] )>=0 and rank((lambda b:[(lambda z,i:[z:=gmul(z,z) for _ in range(i)] and z or z)(b,i) for i in range(8)])(b))==8)
basis=[beta]
for i in range(7): basis.append(gmul(basis[-1],basis[-1]))
toF=[0]*256
for x in range(256):
    v=0
    for i in range(8):
        if x>>i&1: v^=basis[i]
    toF[x]=v
frF={v:x for x,v in enumerate(toF)}
S0=[frF[INV[toF[x]]] for x in range(256)]            # RSSB, involution
rl=lambda x,k:((x<<k)|(x>>(8-k)))&255 if k%8 else x
assert all(S0[rl(x,1)]==rl(S0[x],1) for x in range(256))
circ=[c for c in range(1,256) if bin(c).count('1')&1]   # invertible circulants: odd weight first row
def capply(c,x):      # y = C x with C = sum_{k in c} rho^k
    y=0
    for k in range(8):
        if c>>k&1: y^=rl(x,k)
    return y
seen=set(); n=0
for c1 in circ:
    X=[capply(c1,x) for x in range(256)]
    for ic in (0,255):
        Y=[S0[X[x^ic]] for x in range(256)]
        for c2 in circ:
            # coordinate 0 of C2 y = parity(m & y) with m = bits k such that rho^k y has bit0 = y_{-k}
            m=0
            for k in range(8):
                if c2>>k&1: m|=1<<((-k)%8)
            f=[bin(m&Y[x]).count('1')&1 for x in range(256)]
            for oc in (0,1):
                g=[v^oc for v in f]
                key=min(''.join(str(g[rl(x,k)]) for x in range(256)) for k in range(8))
                if key in seen: continue
                seen.add(key); print(n,c1,c2,ic,oc,''.join(map(str,g))); n+=1
print('normal element',beta,'candidates',n,file=sys.stderr)
