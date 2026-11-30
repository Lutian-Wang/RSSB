"""Offline verification of every witness, including optional HDL simulation."""
import argparse
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

PORT=re.compile(r"\.(\w+)\(([^)]+)\)")
GATE=re.compile(r"(\w+)_X1\s+\w+\s+\((.*)\);")
OUT=re.compile(r"assign y\[(\d+)\] = (\S+);")
FS={"INV":22048,"NAND2":27886,"NAND3":34767,"NAND4":44487,"NOR2":40650,"OAI21":32651,"OAI22":54596}

def netlist(path,n):
    N=1<<n;mask=(1<<N)-1
    values={f"x[{b}]":sum(((i>>b)&1)<<i for i in range(N)) for b in range(n)}
    delays=dict.fromkeys(values,0);outputs={}
    for s in path.read_text().splitlines():
        s=s.strip()
        if hit:=GATE.fullmatch(s):
            typ=hit[1];ports=dict(PORT.findall(hit[2]));node=ports.pop("ZN")
            v={k:values[t] for k,t in ports.items()}
            if typ=="INV":z=~v["A"]
            elif typ=="NOR2":z=~(v["A1"]|v["A2"])
            elif typ.startswith("NAND"):
                z=mask
                for k,vv in v.items():z&=vv
                z=~z
            elif typ=="OAI21":z=~(v["A"]&(v["B1"]|v["B2"]))
            elif typ=="OAI22":z=~((v["A1"]|v["A2"])&(v["B1"]|v["B2"]))
            else:raise ValueError(typ)
            assert node not in values
            values[node]=z&mask;delays[node]=FS[typ]+max(delays[t] for t in ports.values())
        elif hit:=OUT.fullmatch(s):outputs[int(hit[1])]=hit[2]
        elif s!="endmodule" and not s.startswith(("wire ","module ")):raise ValueError(s)
    assert set(outputs)==set(range(n))
    return [sum(((values[outputs[j]]>>x)&1)<<j for j in range(n)) for x in range(N)], [delays[outputs[j]] for j in range(n)]

def properties(s,n):
    N=len(s);assert sorted(s)==list(range(N))
    du=max(max(Counter(s[x]^s[x^a] for x in range(N)).values()) for a in range(1,N))
    l=0;degree_min=n
    for b in range(1,N):
        anf=[(y&b).bit_count()%2 for y in s];spectrum=[1-2*p for p in anf]
        for j in range(n):
            h=1<<j
            for start in range(0,N,2*h):
                for x in range(start,start+h):
                    u,v=spectrum[x],spectrum[x+h]
                    spectrum[x],spectrum[x+h]=u+v,u-v;anf[x+h]^=anf[x]
        l=max(l,max(map(abs,spectrum)));degree_min=min(degree_min,max(x.bit_count() for x,v in enumerate(anf) if v))
    def rot(x,k):return ((x<<k)|(x>>(n-k)))&(N-1)
    r=next(k for k in range(1,n+1) if all(s[rot(x,k)]==rot(y,k) for x,y in enumerate(s)))
    return [du,l,degree_min,r,all(s[y]==x for x,y in enumerate(s)),sum(x==y for x,y in enumerate(s))]

def hdl(folder,models,n,name):
    N=1<<n
    source=f"""module tb;
reg [{n-1}:0] x;
wire [{n-1}:0] y;
reg [{n-1}:0] expected [0:{N-1}];
integer k;
{name} dut(.x(x),.y(y));
initial begin
  $readmemh("{name}.hex",expected);
  for(k=0;k<{N};k=k+1) begin
    x=k; #1;
    if(y!==expected[k]) $fatal(1,"x=%x y=%x ref=%x",x,y,expected[k]);
  end
  $display("PASS {N}/{N}"); $finish;
end
endmodule
"""
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        tb=Path(tmp)/"tb.v";tb.write_text(source);artifact=Path(tmp)/"run.vvp"
        env={**os.environ,"TEMP":tmp,"TMP":tmp,"TMPDIR":tmp}
        subprocess.run([shutil.which("iverilog"),"-g2012","-s","tb","-o",str(artifact),str(models),f"{name}.v",str(tb)],
                       cwd=folder,env=env,check=True,capture_output=True)
        result=subprocess.run([shutil.which("vvp"),str(artifact)],cwd=folder,env=env,check=True,capture_output=True,text=True)
        assert f"PASS {N}/{N}" in result.stdout
def main():
    p=argparse.ArgumentParser();p.add_argument("witnesses",type=Path);p.add_argument("--models",type=Path)
    args=p.parse_args();folder=args.witnesses.resolve()
    records=json.loads((folder/"large.json").read_text())+json.loads((folder/"small.json").read_text())
    results=[]
    for row in records:
        name=row["name"];n=row.get("n",8);s,arr=netlist(folder/f"{name}.v",n)
        assert s==[int(line,16) for line in (folder/f"{name}.hex").read_text().splitlines()]
        assert properties(s,n)==[row[k] for k in ("du","linearity","dmin","r","involutive","fp")]
        assert arr==row["coordinate_fs"] and max(arr)==row["latency_fs"]
        if args.models:hdl(folder,args.models.resolve(),n,name)
        results.append(dict(name=name,inputs_checked=len(s),iverilog=bool(args.models),delay_fs=max(arr),
                            lut_sha256=hashlib.sha256(bytes(s)).hexdigest()))
        print(name,len(s),max(arr),"PASS",flush=True)
    filename="verification.json" if args.models else "verification-python.json"
    (folder/filename).write_text(json.dumps(results,indent=2)+"\n")
if __name__=="__main__":main()
