# Map the 5-bit round functions of the unbalanced MISTY on the same small-function library.
import runpy
from pathlib import Path
D=Path(__file__).resolve().parent
base=runpy.run_path(str(D/'round-maps.py'))
globals().update({k:base[k] for k in ['Net','B','slp','sub','write','xr','options','metrics','json']})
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

