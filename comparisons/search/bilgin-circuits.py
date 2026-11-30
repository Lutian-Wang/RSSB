from auditlib import *
from itertools import permutations
from functools import lru_cache
from heapq import heapify,heappush,heappop
import eval_bilgin_latencies as B
def slp(net,c,pins):
    d={f'x{i}':v for i,v in enumerate(pins)}
    for out,op,args in B.parse_stmts(c):
        vs=[d[s] for s in args]
        if op=='MOV':v=vs[0]
        elif op=='NOT':v=net.gate('INV',vs[0])
        else:
            h=[(net.t[v],v) for v in vs];heapify(h)
            while len(h)>1:
                _,a=heappop(h);_,b=heappop(h);v=net.gate(op+'2',a,b);heappush(h,(net.t[v],v))
            v=h[0][1]
        d[out]=v
    return [d[f'y{i}'] for i in range(len(pins))]
def verify(key,net,outs):
    s=net.evaluate(outs);p=metrics(s);t=max(net.t[o] for o in outs)
    print(key,t,p,flush=True)
    net.save(D/(key+'-net.json'),outs)
    (D/(key+'-map.json')).write_text(json.dumps(dict(mapping=s,properties=p,delay_fs=t)))
    return s
def xr(net,a,b):return [net.gate('XOR2',i,j) for i,j in zip(a,b)]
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
for n,which in [(6,'q2258'),(6,'q2263'),(7,'x3')]:
    net=Net(n)
    verify(f'bdd-{n}-{which}',net,slp(net,getattr(B,f'c_{n}bit_{which}'),list(range(n))))
def both(net,code,pins):
    plus=sub(net,code,pins); out=[]
    for j,v in enumerate(plus):
        candidates=[net.gate('INV',v)]
        if len(pins)<=4:candidates += [net.lut(h^65535,[pins[i] for i in p]) for h,p in options(code,len(pins),j)]
        out.append((v,min(candidates,key=net.t.__getitem__)))
    return out
def merge(net,pin,pair):
    a,na=pair
    return min([net.gate('XOR2',pin,a),net.gate('XNOR2',pin,na)],key=net.t.__getitem__)
for n,kind in [(6,'bridge'),(8,'bridge'),(8,'feistel'),(8,'misty'),(8,'misty-balanced')]:
    net=Net(n);m=n//2;L=list(range(m));R=list(range(m,n))
    F=B.c_3bit_x6 if n==6 else B.c_4bit_x3;G=B.c_3bit_x6 if n==6 else B.c_4bit_ic13
    if kind=='feistel':
        for code in [F,G,F]:L,R=[merge(net,i,p) for i,p in zip(R,both(net,code,L))],L
        outs=R+L
    elif kind=='bridge':
        Z=[merge(net,i,p) for i,p in zip(R,both(net,F,L))]
        outs=sub(net,G,xr(net,L,Z))+sub(net,G,Z)
    elif kind=='misty':
        L=list(range(3));R=list(range(3,8));A=both(net,B.c_5bit_x3,R)
        u=[merge(net,i,p) if i is not None else p[0] for i,p in zip([L[0],None,L[2],L[1],None],A)]
        C=[u[2],u[3],u[0]]
        outs=[merge(net,i,p) for i,p in zip(C,both(net,B.c_3bit_x6,L))]+sub(net,B.c_5bit_x3,u)
    else:
        u=[merge(net,i,p) for i,p in zip(L,both(net,G,R))]
        outs=[merge(net,i,p) for i,p in zip(u,both(net,G,L))]+sub(net,G,u)
    write(f'figure4-{n}-{kind}',net,outs)

ras={};exec((D/'ras-map.py').read_text(encoding='utf-8-sig').rsplit('for n,ts in targets.items():',1)[0],ras)
def variants(net,code,pins):
    p=slp(net,code,pins);out=[]
    tmp=Net(5);s=tmp.evaluate(slp(tmp,code,list(range(5))))
    for j,v in enumerate(p):
        cand=[[v],[net.gate('INV',v)]]
        h=sum(((z>>j)&1)<<i for i,z in enumerate(s))
        for plan,_ in ras['plans'](5,h):
            _,ia,ha,ib,hb,pa,pb,*ops=plan
            def L(ii,h,b):
                ids=[pins[i] for i in ii];return net.lut(h^(65535 if b else 0),(ids+[pins[0]]*4)[:4])
            a=L(ia,ha,pa);b=L(ib,hb,pb)
            for pol,op in enumerate(ops):cand[pol].append(net.gate(op,a,b))
        out.append([min(v,key=net.t.__getitem__) for v in cand])
    return out
net=Net(8);l=list(range(3));r=list(range(3,8));u=[]
def combine(a,p):
    return min((net.gate('XOR2',a,p[0]),net.gate('XNOR2',a,p[1])),key=net.t.__getitem__)
for pin,p in zip((l[0],None,l[2],l[1],None),variants(net,B.c_5bit_x3,r)):u.append(p[0] if pin is None else combine(pin,p))
yL=xr(net,[u[2],u[3],u[0]],sub(net,B.c_3bit_x6,l))
outs=yL+[p[0] for p in variants(net,B.c_5bit_x3,u)]
S=write('misty-5-3-5',net,outs)
assert S==json.loads((D/'figure4-8-misty-map.json').read_text())['mapping']

