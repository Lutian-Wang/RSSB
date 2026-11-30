from validate import *
import importlib.util
from collections import Counter

def lines(p):
    if not p.exists():return []
    data=p.read_bytes()
    return data.decode("utf-16" if data.startswith(b"\xff\xfe") else "utf-8").splitlines()
def properties(s):
    n=(len(s)-1).bit_length();N=1<<n;assert sorted(s)==list(range(N))
    du=max(max(Counter(s[x]^s[x^a] for x in range(N)).values()) for a in range(1,N))
    characters=[sum(((x&a).bit_count()%2)<<x for x in range(N)) for a in range(N)]
    L=0;dm=n
    for a in range(1,N):
        w=sum(((y&a).bit_count()%2)<<x for x,y in enumerate(s))
        L=max(L,max(abs(N-2*(w^c).bit_count()) for c in characters))
        for j in range(n):w^=(w<<(1<<j))&characters[1<<j]
        dm=min(dm,max(x.bit_count() for x in range(N) if w>>x&1))
    r=next(k for k in range(1,n+1) if all(s[shifts(x,k,n)]==shifts(y,k,n) for x,y in enumerate(s)))
    return [du,L,dm,r,all(s[y]==x for x,y in enumerate(s)),sum(i==v for i,v in enumerate(s))]
def chosen_tables():
    chosen={}
    def put(name,s,fs,score,kind="direct",mux=None):
        v=properties(s);assert v[4]
        if name not in chosen or tuple(score)<tuple(chosen[name]["score"]):
            chosen[name]=dict(name=name,s=s,fs=fs,props=v,score=score,kind=kind,mux=mux)
    files=["small3.log","small4.log","small4-d3.log","small5join.hits",
           "walk5-12.hits","walk5-16.hits","small5-high.hits"]
    files.extend(str(p.relative_to(BASE)) for p in sorted((BASE/"levels").glob("*.hits")))
    files.extend(p.name for p in sorted(BASE.glob("fast5-*.hits")))
    for file in files:
        for l in lines(BASE/file):
            if not l.startswith("HIT "):continue
            n,u,lam,fs,du,linear,d,fp,*s=map(int,l.split()[1:])
            if "-d3" in file and (u,lam)!=(4,8):continue
            name=f"i{n}_u{u}_l{lam}"+("_degree3" if "-d3" in file else "")
            put(name,s,fs,[fs,-d,linear])
            if n==5 and du<=4 and linear<=12:
                put("i5_u4_l16",s,fs,[fs,-d,linear])
    for line in lines(BASE/"rewire5.hits"):
        row=list(map(int,line.split()));n,r,du,l,d,fp,fs=row[:7];s=row[-32:]
        for u,lam in [(4,16),(4,12)]:
            if du<=u and l<=lam:put(f"i5_u{u}_l{lam}",s,fs,[fs,-d,l])
    for line in lines(BASE/"rs1-5.hits"):
        row=list(map(int,line.split()));n,r,inv,du,l,d,fp,fs=row[:8];s=row[-32:]
        for u,lam in [(4,16),(4,12)]:
            if inv and du<=u and l<=lam:put(f"i5_u{u}_l{lam}",s,fs,[fs,-d,l])
    for n in (6,7):
        for line in lines(BASE/f"rs1-{n}.hits"):
            row=list(map(int,line.split()));_,r,inv,du,l,d,fp,fs=row[:8];s=row[-(1<<n):]
            if inv:put(f"i{n}_r1",s,fs,[du,l,fs,-d])
    for file in ("pair6strict.hits","multi6-r2.hits","multi6-r3.hits"):
        for line in lines(BASE/file):
            row=list(map(int,line.split()));r,du,l,d,fp,fs=row[:6];s=row[-64:]
            if properties(s)[3]==r:put(f"i6_r{r}",s,fs,[du,l,fs,-d])
    small=chosen["i3_u2_l4"]
    q=small["s"];double=[q[x&7]|(q[x>>3]<<3) for x in range(64)]
    assert properties(double)[:5]==[16,32,2,3,True]
    put("i6_r3",double,small["fs"],[16,32,small["fs"],-2],"blocks")
    apn=lines(BASE/"apn-upper.hits")[-1].split()
    s=list(map(int,apn[apn.index("S")+1:]));fs=int(apn[1]);mux=list(map(int,apn[apn.index("mux")+1:apn.index("delays")]))
    put("i5_apn_inverse",s,fs,[fs],"mux",mux)
    return list(chosen.values())

def coordinate(s,j,n):
    N=1<<n
    pins=[k for k in range(n) if any(((s[x]^s[x^(1<<k)])>>j)&1 for x in range(N))]
    assert len(pins)<=5
    width=min(5,n)
    pins=sorted(pins+[k for k in range(n) if k not in pins][:width-len(pins)])
    f=0
    for x in range(1<<width):
        y=sum(((x>>i)&1)<<p for i,p in enumerate(pins));f|=((s[y]>>j)&1)<<x
    return f,pins

class Builder:
    def __init__(self,words,extra_library=None):
        file=PKG/"02_exact_search/out/l115.bin";d=np.memmap(file,dtype="<u4",mode="r").reshape(-1,2)
        split=np.flatnonzero(np.diff(d[:,1]))+1
        bounds=[0,*map(int,split),len(d)];self.raw={};extra=[]
        for a,b in zip(bounds,bounds[1:]):
            t=int(d[a,1]);f=d[a:b,0]
            for w in words:
                i=int(np.searchsorted(f,w))
                if i<len(f) and int(f[i])==w:
                    self.raw[w]=t
                    if t>87314:extra.append((w,t))
            if t<=87314:low=b
        if extra_library:
            full=np.memmap(extra_library,dtype="<u4",mode="r").reshape(-1,2)
            split=np.flatnonzero(np.diff(full[:,1]))+1
            bounds=[0,*map(int,split),len(full)]
            for a,b in zip(bounds,bounds[1:]):
                t=int(full[a,1]);f=full[a:b,0]
                for w in words:
                    i=int(np.searchsorted(f,w))
                    if i<len(f) and int(f[i])==w:self.raw[w]=min(t,self.raw.get(w,10**9))
            extra=[(w,t) for w,t in self.raw.items() if t>87314]
        base=d[:low].astype(np.int64);allrows=np.unique(np.vstack((base,np.array(extra,dtype=np.int64).reshape(-1,2))),axis=0)
        spec=importlib.util.spec_from_file_location("recon",PKG/"02_exact_search/recon5.py")
        m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
        self.lib=m.Lib.__new__(m.Lib);self.lib.f,self.lib.t=allrows.T;self.lib.of,self.lib.ot=base.T
    def make(self,net,word,pins):
        comp=word^0xffffffff
        negate=self.raw.get(comp,10**9)+22048<self.raw.get(word,10**9)
        truth=comp if negate else word
        assert self.raw.get(truth,10**9)<=115200, (hex(word),pins)
        gates=[];out=self.lib.build(truth,gates,{})
        signal={f"v{k}":f"x[{p}]" for k,p in enumerate(pins)}
        for name,kind,args in gates:
            g=next(k for k,x in NAMES.items() if x==kind)
            signal[name]=net.add(g,[signal[x] for x in args])
        return net.add(2,[signal[out]]) if negate else signal[out]

def verify_generic(path,truth):
    n=(len(truth)-1).bit_length();N=1<<n
    values={f"x[{j}]":sum(((x>>j)&1)<<x for x in range(N)) for j in range(n)}
    arr=dict.fromkeys(values,0);coords={};times={};cells=0
    for line in path.read_text().splitlines():
        line=line.strip()
        if m:=independent.GATE.fullmatch(line):
            kind=m[1];ports=dict(independent.PORT.findall(m[2]));out=ports.pop("ZN")
            values[out]=independent.gate_value(kind,{p:values[v] for p,v in ports.items()})&((1<<N)-1)
            arr[out]=independent.DELAYS[kind]+max(arr[v] for v in ports.values());cells+=1
        elif m:=independent.OUTPUT.fullmatch(line):
            coords[int(m[1])]=values[m[2]];times[int(m[1])]=arr[m[2]]
    assert all(sum(((coords[j]>>x)&1)<<j for j in range(n))==y for x,y in enumerate(truth))
    return [times[j] for j in range(n)],cells

def main():
    records=chosen_tables();wordset=set()
    for row in records:
        s=row["s"];n=(len(s)-1).bit_length()
        if n<5:continue
        for j in range(n):
            w,_=coordinate(s,j,n);wordset.update([w,w^0xffffffff])
    builder=Builder(wordset);folder=BASE/"witnesses";folder.mkdir(exist_ok=True)
    results=[]
    for spec in records:
        name=spec["name"];s=spec["s"];n=(len(s)-1).bit_length();net=Net(n,name)
        for j in range(n):
            w,pins=coordinate(s,j,n)
            if n<=4:
                if n==3:w|=w<<8;pins+=[pins[0]]
                z=net.lib4(w,pins,{})
            elif spec["kind"]=="blocks":
                q=next(a["s"] for a in records if a["name"]=="i3_u2_l4")
                f,p=coordinate(q,j%3,3);p=[k+3*(j//3) for k in p]
                z=net.lib4(f|(f<<8),p+[p[0]],{})
            elif spec["kind"]=="mux" and spec["mux"][j]>=0:
                k=spec["mux"][j];p=[i for i in range(5) if i!=k]
                lo=hi=0
                for i in range(16):
                    x=sum(((i>>a)&1)<<b for a,b in enumerate(p))
                    lo|=((s[x]>>j)&1)<<i;hi|=((s[x|(1<<k)]>>j)&1)<<i
                b=net.lib4(hi,p,{});a=net.lib4(lo,p,{});x=f"x[{k}]"
                z=net.add(3,[net.add(3,[net.add(2,[x]),a]),net.add(3,[x,b])])
            else:z=builder.make(net,w,pins)
            net.lines.append(f"  assign y[{j}] = {z};")
        net.save(folder);(folder/(name+".hex")).write_text("".join(f"{y:02x}\n" for y in s))
        arr,cells=verify_generic(folder/(name+".v"),s)
        assert max(arr)==spec["fs"],(name,arr,spec["fs"])
        du,l,d,r,inv,fp=properties(s)
        data=dict(name=name,n=n,du=du,linearity=l,dmin=d,r=r,involutive=inv,fp=fp,latency_fs=max(arr),coordinate_fs=arr,cells=cells)
        results.append(data);print(name,du,l,d,r,inv,fp,max(arr),flush=True)
    (folder/"small.json").write_text(json.dumps(results,indent=2))
if __name__=="__main__":main()
