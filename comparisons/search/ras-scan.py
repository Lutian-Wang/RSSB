from auditlib import *
from zipfile import ZipFile
from functools import lru_cache
from itertools import combinations
from collections import Counter
import re
z=ZipFile(D/'ras-results.zip')
targets={6:[(4,16,4),(3,32,16)],7:[(4,32,8),(3,64,32)],8:[(3,128,64)]}
def rasfiles(n,d,L,U):
    rex=rf'/S{n}D{d}[^/]*_L{L}U{U}\.txt$'
    return sorted(p for p in z.namelist() if re.search(rex,p) or (n,d,L,U)==(6,4,16,4) and p.endswith('/S6D4_16_16_4.txt'))
def rows(n,d,L,U):
    for p in rasfiles(n,d,L,U):
        for j,l in enumerate(z.read(p).decode().splitlines()):
            if l.strip():yield p,j+1,[int(a,16) for a in l.strip().strip(',').split(',')]
def coords(s):
    n=len(s).bit_length()-1
    for i in range(n):
        f=[v>>i&1 for v in s];ids=[j for j in range(n) if any(f[x]!=f[x^(1<<j)] for x in range(len(f)))]
        w=sum(f[sum((x>>k&1)<<j for k,j in enumerate(ids))]<<x for x in range(1<<len(ids)))
        yield tuple(ids),w
if __name__=='__main__':
 for n,ts in targets.items():
    for d,L,U in ts:
        cc=set(); inv=0; ct=0
        for p,j,s in rows(n,d,L,U):
            ct+=1;inv+=all(s[s[x]]==x for x in range(len(s)));cc.update((len(ids),w) for ids,w in coords(s))
        print(n,d,ct,inv,Counter(k for k,w in cc),[(k,hex(w)) for k,w in list(cc)[:4]])
