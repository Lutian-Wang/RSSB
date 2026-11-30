from pathlib import Path
import numpy as np

def mul(a,b):
    c=0
    while b:
        if b&1: c ^= a
        b >>= 1
        a <<= 1
        if a & 32: a ^= 0x25
    return c

def power(x,d):
    y=1
    for _ in range(d): y=mul(y,x)
    return y

def walsh_signature(f):
    return sorted(abs(32-2*int(f^m).bit_count()) for m in masks)

masks=[sum(((a&x).bit_count()%2)<<x for x in range(32)) for a in range(32)]
ref=sum((power(x,15)&1)<<x for x in range(32))
data=np.memmap('work/paper-rerun/out/l115.bin',dtype='<u4',mode='r').reshape(-1,2)
target=np.array(walsh_signature(ref))
assert all(walsh_signature(sum(((power(x,15)&b).bit_count()%2)<<x for x in range(32)))==list(target) for b in range(1,32))
keep=[]
for start in range(0,len(data),65536):
    z=data[start:start+65536]
    f=z[z[:,1]<110471,0]
    f=f[np.bitwise_count(f)==16]
    if not len(f): continue
    f=np.where(f&1,~f,f)
    w=np.stack([np.abs(32-2*np.bitwise_count(f^m).astype('int8')) for m in masks],axis=1)
    keep.append(f[(np.sort(w,axis=1)==target).all(axis=1)])
f=np.unique(np.concatenate(keep))
f.tofile('work/apn_filtered.bin')
print('Walsh profile:',target)
print('Matching coordinates:',len(f))
