from auditlib import *
from heapq import heapify,heappop,heappush
import sys,re
sys.path.insert(0,str(ROOT/'05_hardware/hw/tools'))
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
for n,which in [(6,'q2258'),(6,'q2263'),(7,'x3')]:
    net=Net(n);outs=slp(net,getattr(B,f'c_{n}bit_{which}'),list(range(n)))
    s=verify(f'bdd-{n}-{which}',net,outs)
    tb=(ROOT/f'05_hardware/hw/verilog/tb_bilgin_{n}bit_{which}.v').read_text()
    assert s==[int(x) for x in re.findall(r"exp\[\d+\] = \d+'d(\d+)",tb)]
for n,kind in [(6,'bridge'),(8,'bridge'),(8,'feistel')]:
    m=n//2;net=Net(n);L=list(range(m));R=list(range(m,n))
    F=B.c_3bit_x6 if n==6 else B.c_4bit_x3
    G=B.c_3bit_x6 if n==6 else B.c_4bit_ic13
    if kind=='feistel':
        for code in [F,G,F]:L,R=R,xr(net,L,slp(net,code,R))
        outs=R+L
    else:
        Z=xr(net,R,slp(net,F,L))
        outs=slp(net,G,Z)+slp(net,G,xr(net,L,Z))
    verify(f'bdd-{n}-{kind}',net,outs)
s=[int(x,16) for line in (ROOT/'03_joint_search/results/rs176_invol/sbox.txt').read_text().splitlines() if not line.startswith('#') for x in line.split()]
print('rssb-176', metrics(s))

