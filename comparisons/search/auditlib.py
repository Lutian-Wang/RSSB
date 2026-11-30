from pathlib import Path
from itertools import product
from struct import iter_unpack
import json
import numpy as np
D=Path(__file__).resolve().parent
ROOT=D.parents[1]/'search/core'
REC=list(iter_unpack('<iB4H',(D/'lib_LN_c0.bin').read_bytes()))
GATES=('IN','CONST','INV','NAND2','NAND3','NAND4','OAI21','OAI22','NOR2','AND2','XNOR2','XOR2')
DELAY=dict(zip(GATES,(0,0,22048,27886,34767,44487,32651,54596,40650,40171,57604,73019)))
AR=[0,0,1,2,3,4,3,4,2,2,2,2]
def metrics(a):
    a=np.array(a,dtype=int); N=len(a); n=N.bit_length()-1; x=np.arange(N)
    assert len(set(a))==N
    comps=np.array([[(int(m&v).bit_count()&1) for v in a] for m in range(1,N)])
    anf=comps.copy(); walsh=1-2*comps.copy()
    for k in range(n):
        stride=1<<k
        q=anf.reshape(-1,2,stride);q[:,1]^=q[:,0]
        w=walsh.reshape(-1,2,stride); l=w[:,0].copy(); r=w[:,1].copy()
        w[:,0]=l+r;w[:,1]=l-r
    deg=np.max(anf*np.array([v.bit_count() for v in range(N)]),axis=1)
    du=max(np.bincount(a^a[x^i],minlength=N).max() for i in range(1,N))
    return dict(du=int(du),L=int(np.abs(walsh).max()),dmin=int(min(deg)),dmax=int(max(deg)),invol=bool(np.array_equal(a[a],x)))
class Net:
    def __init__(self,n):
        self.n=n;self.ops=[];self.cache={};self.t=[0]*n
    def gate(self,op,*ins):
        key=(op,*ins)
        if key not in self.cache:
            self.cache[key]=len(self.t); self.ops.append(key);self.t.append(max(self.t[i] for i in ins)+DELAY[op])
        return self.cache[key]
    def lut(self,h,ins):
        t,g,*args=REC[h]
        if g==0:return ins[args[0]]
        return self.gate(GATES[g],*(self.lut(i,ins) for i in args[:AR[g]]))
    def save(self,path,outs):
        Path(path).write_text(json.dumps(dict(inputs=self.n,gates=self.ops,outputs=outs)),encoding='utf8')
    def evaluate(self,outs):
        N=1<<self.n; mask=(1<<N)-1
        v=[sum(((i>>j)&1)<<i for i in range(N)) for j in range(self.n)]
        for op,*args in self.ops:
            a=[v[k] for k in args]
            if op=='INV': b=~a[0]
            elif op.startswith('NAND') or op=='AND2':
                b=mask
                for i in a:b &=i
                if op.startswith('NAND'):b=~b
            elif op=='NOR2':b=~(a[0]|a[1])
            elif op=='OAI21':b=~((a[0]|a[1])&a[2])
            elif op=='OAI22':b=~((a[0]|a[1])&(a[2]|a[3]))
            elif op=='XOR2':b=a[0]^a[1]
            elif op=='XNOR2':b=~(a[0]^a[1])
            v.append(b&mask)
        return [sum(((v[id]>>i)&1)<<j for j,id in enumerate(outs)) for i in range(N)]
def rot(x,k,n):return ((x<<k)|(x>>(n-k)))&((1<<n)-1) if k else x
