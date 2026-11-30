from pathlib import Path
import runpy
D=Path(__file__).resolve().parent
x=runpy.run_path(str(D/'round-maps.py'));globals().update({k:x[k] for k in ['Net','B','slp','sub','verify','write','xr','options','metrics','json']})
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

