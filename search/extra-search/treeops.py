from functools import lru_cache
from itertools import combinations
from pathlib import Path
import numpy as np

BASE=Path(__file__).resolve().parent
PKG=BASE.parent/"core"
LIB=PKG/"03_joint_search/code/lib_LN_c0.bin"
AR=[0,0,1,2,3,4,3,4,2]
D=[0,0,22048,27886,34767,44487,32651,54596,40650]
M=(1<<256)-1
SUB=list(combinations(range(8),4))
REC=np.fromfile(LIB,dtype=[("t","<i4"),("g","u1"),("ops","<u2",4)])
COST=REC['t']
ORDER=np.argsort(COST, kind="stable")
XY=[[sum(((x>>v)&1)<<j for j,v in enumerate(p)) for x in range(256)] for p in SUB]
LIFT=[[sum(1<<x for x,j in enumerate(row) if j==i) for i in range(16)] for row in XY]
@lru_cache(None)
def expand(sub,f):
    return sum(q for i,q in enumerate(LIFT[sub]) if f&(1<<i))
def apply(g,a):
    if g==2:return M^a[0]
    if g==3:return M^(a[0]&a[1])
    if g==4:return M^(a[0]&a[1]&a[2])
    if g==5:return M^(a[0]&a[1]&a[2]&a[3])
    if g==6:return M^((a[0]|a[1])&a[2])
    if g==7:return M^((a[0]|a[1])&(a[2]|a[3]))
    if g==8:return M^(a[0]|a[1])
    raise ValueError(g)
def parse(line):
    tokens=iter(line.split()[1:])
    def read():
        op=next(tokens)
        if op=="L":return ("L",int(next(tokens)),int(next(tokens)))
        assert op=="C"; g=int(next(tokens))
        return (g,*(read() for _ in range(AR[g])))
    t=read();assert next(tokens,None) is None;return t
def serial(t):
    if t[0]=="L":return f"L {t[1]} {t[2]}"
    return f"C {t[0]} "+" ".join(serial(child) for child in t[1:])
@lru_cache(250000)
def value(t):
    if t[0]=="L":return expand(t[1],t[2])
    return apply(t[0],[value(c) for c in t[1:]])
@lru_cache(250000)
def delay(t):
    if t[0]=="L":return int(COST[t[2]])
    return D[t[0]]+max(delay(c) for c in t[1:])
def at(t,path):
    for j in path:t=t[j]
    return t
def replace(t,path,q):
    if not path:return q
    j,*rest=path;return (*t[:j],replace(t[j],rest,q),*t[j+1:])
def paths(t,p=()):
    yield p
    if t[0]!="L":
        for j in range(1,len(t)):yield from paths(t[j],p+(j,))
def forced(t,path,v):
    if not path:return v
    j,*rest=path
    return apply(t[0],[forced(c,rest,v) if k==j else value(c) for k,c in enumerate(t[1:],1)])
def solve_leaf(care,want,budget):
    if budget<0:return
    possible=ORDER[:np.searchsorted(COST[ORDER],budget,side="right")]
    for s,lifts in enumerate(LIFT):
        yes=no=0
        for i,column in enumerate(lifts):
            if column&want:yes|=1<<i
            if column&(care^want):no|=1<<i
            if yes&no:break
        else:
            fits=possible[((possible&yes)==yes)&((possible&no)==0)]
            if len(fits):yield ("L",s,int(fits[0]))
def reads(p): return parse(p.read_text().splitlines()[1])
def shifts(x,k,n=8):
    k%=n;return ((x<<k)|(x>>(n-k)))&((1<<n)-1)
def table(gens):
    r=len(gens)
    return [sum(((gens[j%r]>>shifts(x,-(j-j%r)))&1)<<j for j in range(8)) for x in range(256)]
