from auditlib import *
from functools import lru_cache
from itertools import combinations
from collections import Counter
from zipfile import ZipFile
import runpy
R=runpy.run_path(str(D/'ras-scan.py'))
rows=R['rows'];coords=R['coords'];targets=R['targets']
@lru_cache(None)
def translated(k,w):
    return [sum((w>>(x^a)&1)<<x for x in range(1<<k)) for a in range(1<<k)]
@lru_cache(None)
def leaf_tt(terms):
    ids=tuple(j for j in range(6) if any(t>>j&1 for t in terms))
    h=0
    for x in range(16):
        xx=sum((x>>i&1)<<j for i,j in enumerate(ids))
        h|=(sum((xx&t)==t for t in terms)%2)<<x
    return ids,h
def anf(k,w):
    a=[w>>x&1 for x in range(1<<k)]
    for j in range(k):
        for i in range(1<<k):
            if i>>j&1:a[i]^=a[i^(1<<j)]
    return [i for i,v in enumerate(a) if v]
@lru_cache(None)
def compress(k,ids):
    return np.array([sum((x>>j&1)<<i for i,j in enumerate(ids)) for x in range(1<<k)])
@lru_cache(None)
def lv(k,ids,h):
    ext=translated(4,h);return np.array([[REC[ext[c]^(65535 if b else 0)][0] for c in compress(k,ids)] for b in range(2)])
def scatter(x,ids):return sum((x>>i&1)<<j for i,j in enumerate(ids))
@lru_cache(None)
def plans(k,h):
    # A shared input translation and independently chosen output polarities are absorbed into the leaves.
    terms=anf(k,h)
    if k<=4:
        ids=tuple(range(k));v=h*((65535)//((1<<(1<<k))-1));return [(('leaf',ids,v),lv(k,ids,v))]
    candidates=[]
    # Split the ANF into two functions. Both leaves may use the same input.
    non=[t for t in terms if t];cn=int(0 in terms)
    if len(non)<=16:
        for bits in range(1,1<<(len(non)-1)):
            A=tuple(t for j,t in enumerate(non) if bits>>j&1); B=tuple(t for j,t in enumerate(non) if not(bits>>j&1))
            sa=0;sb=0
            for t in A:sa|=t
            for t in B:sb|=t
            if max(sa.bit_count(),sb.bit_count())>4:continue
            ia,ha=leaf_tt(A);ib,hb=leaf_tt(B)
            va=lv(k,ia,ha);vb=lv(k,ib,hb)
            for pa in range(2):
                for pb in range(2):
                    base=np.maximum(va[pa],vb[pb])
                    codes=[('XNOR2' if cn^pa^pb^out else 'XOR2') for out in (0,1)]
                    candidates.append((('sum',ia,ha,ib,hb,pa,pb,*codes),np.array([base+DELAY[c] for c in codes])))
    return candidates
def fixed(net,k,h,pins):
    if k<=4:
        rep=65535//((1<<(1<<k))-1)
        return net.lut(h*rep,(list(pins)+[pins[0]]*4)[:4])
    m=(1<<(1<<(k-1)))-1
    a=fixed(net,k-1,h&m,pins[:-1]);b=fixed(net,k-1,h>>(1<<(k-1)),pins[:-1])
    if a==b:return a
    s=pins[-1];ns=net.gate('INV',s)
    return net.gate('NAND2',net.gate('NAND2',ns,a),net.gate('NAND2',s,b))
@lru_cache(None)
def score(k,h):
    pp=plans(k,h)
    if pp:
        times=np.stack([v for _,v in pp]);return times.min(axis=0),times.argmin(axis=0)
    # The fallback circuit also covers coordinates without a two-leaf parity decomposition.
    hs=translated(k,h);mask=(1<<(1<<k))-1
    times=[]
    for pol in (0,1):
        line=[]
        for v in hs:
            net=Net(k);o=fixed(net,k,v^(mask if pol else 0),tuple(range(k)));line.append(net.t[o])
        times.append(line)
    return np.array(times),None
def restore(net,k,h,ids,c,pol):
    T,P=score(k,h)
    if P is None:return fixed(net,k,translated(k,h)[c]^(((1<<(1<<k))-1) if pol else 0),ids)
    plan=plans(k,h)[P[pol,c]][0]
    def L(ii,hh,b):
        cc=int(compress(k,ii)[c]);pins=[ids[j] for j in ii];pins=(pins+[ids[0]]*4)[:4]
        return net.lut(translated(4,hh)[cc]^(65535 if b else 0),pins)
    if plan[0]=='leaf':return L(plan[1],plan[2],pol)
    _,ia,ha,ib,hb,pa,pb,c0,c1=plan
    return net.gate((c0,c1)[pol],L(ia,ha,pa),L(ib,hb,pb))
for n,ts in targets.items():
 for d,L,U in ts:
    key=f'ras-{n}-d{d}';best=None;total=0; inv=0
    for fn,j,s in rows(n,d,L,U):
        total+=1;inv+=all(s[s[x]]==x for x in range(1<<n))
        co=list(coords(s));overall=np.zeros(1<<n,dtype=int);pout=np.zeros_like(overall)
        for i,(ids,w) in enumerate(co):
            tt,_=score(len(ids),w);tv=tt[:,compress(n,ids)]
            overall=np.maximum(overall,tv.min(axis=0));pout|=(tv[1]<tv[0]).astype(int)<<i
        c=int(overall.argmin());t=int(overall[c])
        if best is None or t<best[0]:best=(t,fn,j,s,co,c,int(pout[c]))
    t,fn,j,raw,co,c,b=best;net=Net(n)
    outs=[restore(net,len(ids),w,ids,int(compress(n,ids)[c]),b>>i&1) for i,(ids,w) in enumerate(co)]
    s=[raw[x^c]^b for x in range(1<<n)]
    assert net.evaluate(outs)==s and max(net.t[o] for o in outs)==t
    p=metrics(s);print(key,total,t,fn,j,c,b,p,flush=True);net.save(D/(key+'-net.json'),outs)
    (D/(key+'-map.json')).write_text(json.dumps(dict(release_file=fn,line=j,screened=total,raw_involutions=inv,input_xor=c,output_xor=b,delay_fs=t,properties=p,mapping=s)))
