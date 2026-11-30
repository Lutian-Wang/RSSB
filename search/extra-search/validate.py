import itertools,json,re,sys
from pathlib import Path
from treeops import *

sys.path.insert(0,str(BASE.parent/"rotation-period/search"))
import verify_witnesses as independent
PORTS={2:["A"],3:["A1","A2"],4:["A1","A2","A3"],5:["A1","A2","A3","A4"],
       6:["B1","B2","A"],7:["A1","A2","B1","B2"],8:["A1","A2"]}
NAMES={2:"INV",3:"NAND2",4:"NAND3",5:"NAND4",6:"OAI21",7:"OAI22",8:"NOR2"}
class Net:
    def __init__(self,n,name):
        self.name=name;self.n=n;self.lines=[f"module {name}(input [{n-1}:0] x, output [{n-1}:0] y);"]
        self.gates=0
    def add(self,g,args):
        name=f"w{self.gates}";self.gates+=1
        ports=[f".{p}({a})" for p,a in zip(PORTS[g],args)]+[f".ZN({name})"]
        self.lines += [f"  wire {name};", f"  {NAMES[g]}_X1 u{name} ({', '.join(ports)});"]
        return name
    def lib4(self,f,pins,memo):
        key=(int(f),tuple(pins))
        if key not in memo:
            rec=REC[f];g=int(rec['g']);ops=rec["ops"];a=int(ops[0])
            if g==0:out=f"x[{pins[a]}]"
            else:out=self.add(g,[self.lib4(int(x),pins,memo) for x in ops[:AR[g]]])
            memo[key]=out
        return memo[key]
    def tree(self,t,shift,memo):
        if t[0]=="L":return self.lib4(t[2],[(v+shift)%self.n for v in SUB[t[1]]],memo)
        return self.add(t[0],[self.tree(c,shift,memo) for c in t[1:]])
    def save(self,folder):
        (folder/(self.name+".v")).write_text("\n".join(self.lines+["endmodule",""]),encoding="ascii")

def verify8(folder,name,trees,truth,shift=0):
    net=Net(8,name);r=len(trees)
    for j in range(8):
        z=(j-shift)%8
        out=net.tree(trees[z%r],z-z%r,{})
        net.lines.append(f"  assign y[{j}] = {out};")
    net.save(folder);got,arr,counts=independent.simulate(folder/(name+".v"))
    assert list(truth)==got
    info=independent.inspect(got)
    (folder/(name+".hex")).write_text("".join(f"{v:02x}\n" for v in got))
    return dict(name=name,**info,latency_fs=max(arr),coordinate_fs=arr,cells=sum(counts.values()))
def field_table(c1,c2,ic,oc):
    def mul(x,y):
        z=0
        while y:
            if y&1:z^=x
            y>>=1;x<<=1
            if x&256:x^=0x11b
        return z
    from functools import reduce
    from operator import xor
    def circ(x,c):return reduce(xor,(shifts(x,k) for k in range(8) if c>>k&1),0)
    basis=[0x20]
    for k in range(7):basis.append(mul(basis[-1],basis[-1]))
    to=[reduce(xor,(v for i,v in enumerate(basis) if x>>i&1),0) for x in range(256)]
    back={v:i for i,v in enumerate(to)}
    inv=[0]+[next(y for y in range(1,256) if mul(x,y)==1) for x in range(1,256)]
    return [circ(back[inv[to[circ(x^ic,c1)]]],c2)^(255 if oc else 0) for x in range(256)]
def large():
    out=BASE/"witnesses";out.mkdir(exist_ok=True)
    screened={a['id']:a for a in json.loads((BASE/"inversion/screen.json").read_text())}
    source={int(p[0]):list(map(int,p[1:5])) for line in (PKG/"04_rssb_inversion/cands.txt").read_text().splitlines() for p in [line.split()]}
    checks=[]
    for file in sorted((BASE/"inversion").glob("id*_*.res")):
        ident=int(file.stem.split("_")[0][2:]);row=screened[ident]
        tt=row["generator"];t=reads(file);bits=sum((int(b)<<k) for k,b in enumerate(tt))
        assert bits==value(t);raw=table([bits]);assert raw==field_table(*source[ident])
        for opt in row["rotations"]:
            k=opt["rotation"];truth=[shifts(y,k) for y in raw]
            data=verify8(out,file.stem+f"_rot{k}",[t],truth,k)
            assert data['involutive'] and (data['du'],data['linearity'],data['dmin'])==(4,32,7)
            assert data['latency_fs']<=180538 and sum(x==y for x,y in enumerate(truth))==opt['fixed']
            checks.append(dict(**data,fp=opt["fixed"],id=ident,k=k))
    candidates={}
    for line in (BASE/"joint/campaign.log").read_text().splitlines():
        p=line.split();bd=int(p[1]);seed=int(p[p.index('seed')+1])
        file=BASE/f"joint/r2_{bd}_{seed}.res"
        if file.exists():
            m=p.index("best");u,l,d=map(int,p[m+1:m+4]);rank=(u,l,-d)
            key=(bd,u,l,d)
            if key not in candidates:candidates[key]=(bd,u,l,d,file)
    for bd,u,l,d,file in candidates.values():
        # Keep the undominated verified circuit triples at each tested budget.
        if any(b==bd and (v,w,-deg)!=(u,l,-d) and v<=u and w<=l and deg>=d
               for b,v,w,deg in candidates):continue
        lines=file.read_text().splitlines();truth=list(map(int,lines[0].split()[1:]))
        trees=list(map(parse,lines[1:]));data=verify8(out,file.stem,trees,truth)
        assert (data['du'],data['linearity'],data['dmin'],data['r'])==(u,l,d,2)
        assert data['latency_fs']<=bd and data['involutive']==(bd==175773)
        checks.append(dict(**data,fp=sum(x==y for x,y in enumerate(truth)),budget=bd))
    (out/"large.json").write_text(json.dumps(checks,indent=2))
    for x in checks:print(x["name"],x["du"],x["linearity"],x["dmin"],x["latency_fs"],x["involutive"],x["fp"])
if __name__=="__main__":large()
