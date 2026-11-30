"""Check coverage, budgets, and the independently verified winning circuits."""
from collections import Counter
import json
from pathlib import Path
import re
from verify_package import properties

base=Path(__file__).resolve().parent
pkg=base.parent/"core"
def read(path):
    raw=path.read_bytes()
    return raw.decode("utf-16" if raw.startswith(b"\xff\xfe") else "utf-8-sig")
def ended(path,result):
    last=read(path).splitlines()[-1]
    m=re.fullmatch(r"END hit=(\d+) completed_anchors=(\d+) assigned=(\d+)",last)
    assert m and int(m[1])==result and (result or m[2]==m[3]),(path,last)

def coverage():
    arrivals={round(1000*float(t)) for t in re.findall(r"t=\s*([0-9.]+)",read(pkg/"02_exact_search/logs/l115.log"))}
    possible=sorted(arrivals|{t+22048 for t in arrivals})
    # Entire-cap independent checks for the two weaker goals include all lower levels.
    for u in [8,6]:ended(base/f"cert5-{u}-16.log",0)
    ended(base/"cert5-4-12.log",0)
    for l,winner in [(16,97953),(12,100069)]:
        # dU <= 4 implies dU <= 6; all T < 93.188 are already excluded.
        if l==16:
            for i in (0,1):ended(base/f"fast5-16-{i}.log",0)
        else:ended(base/"fast5-12-0.log",0)
        levels=[t for t in possible if 93188<t<=winner]
        for t in levels:ended(base/f"levels/u4-l{l}-{t}.log",int(t==winner))
        print(f"5-bit U=4 L={l} coverage OK, all lower layers excluded, first hit {winner} fs")
    for lim in [115200,115235]:
        assert "END hit=0 scanned=533376 total=533376" in read(base/f"apn-t{lim}.log")
    assert "END hit=1" in read(base/"apn-t115236.log")
    full={round(1000*float(t)) for t in re.findall(r"t=\s*([0-9.]+)",read(base/"bottom99.log"))}
    next_delays={t+d for t in full for d in [22048,27886,34767,44487,32651,54596,40650] if 115200<t+d<=115236}
    assert next_delays=={115236}
    print("5-bit APN, only possible new last-gate arrival in (115200,115236] fs is 115236 fs")
    def multiply(x,y):
        z=0
        while y:
            if y&1:z^=x
            y>>=1;x<<=1
            if x&32:x^=37
        return z
    def power(x,e):
        y=1
        for _ in range(e):y=multiply(x,y)
        return y
    lin=[properties([power(x,e) for x in range(32)],5)[1] for e in (3,5,7,11,15)]
    assert lin==[8,8,8,8,12]
    print("5-bit power classes x^3,x^5,x^7,x^11,x^15 have absolute Walsh maxima",lin)
    family=read(base/"apn-family.log")
    assert "319979520" in family and "31, all D(x)=c*x" in family and "533376" in family

def campaign():
    rows=json.loads(read(base/"inversion/screen.json"))
    fp=Counter(o["fixed"] for r in rows for o in r["rotations"])
    assert len(rows)==32 and fp=={2:32,18:32}
    attempts=[list(map(int,l.split()[:5])) for l in read(base/"inversion/restarts.log").splitlines()]
    assert len(attempts)==3173 and len(set((i,s,r) for i,s,r,h,t in attempts))==len(attempts)
    assert {(i,s,r) for i,s,r,hd,_ in attempts if hd==0}=={(92,6366,7),(774,6366,52)}
    runs=[s.split() for s in read(base/"joint/campaign.log").splitlines()]
    assert Counter(r[1] for r in runs)=={"150003":10,"152652":10,"175773":10}
    assert [(r[1],r[r.index("seed")+1]) for r in runs if r[r.index("hit")+1]=="1"]==[("152652","844301")]
    for n,normal,inv,count in [(6,6,16,196),(7,8,44,128)]:
        assert f"actual_distinct_involutions={count} min_DU={normal} min_involutive_DU={inv}" in read(base/f"rs1-{n}.log")
    assert "COMPLETE prefixes=36417 skipped_free_over_8=0" in read(base/"pair6strict.log")
    rec=json.loads(read(base/"witnesses/verification.json"))
    assert len(rec)==22 and all(x["iverilog"] for x in rec) and sum(x["inputs_checked"] for x in rec)==2376
    small=json.loads(read(base/"witnesses/small.json"))
    expected={"i3_u2_l4":73301,"i4_u4_l8":82585,"i4_u4_l8_degree3":87247,
              "i4_u6_l8":82585,"i4_u8_l16":65302,"i5_u4_l12":100069,"i5_u4_l16":97953,
              "i5_u6_l16":93188,"i5_u8_l16":87350,"i5_apn_exact":115236}
    assert expected=={r["name"]:r["latency_fs"] for r in small if r["name"] in expected}
    assert "COMPLETE 4 46206736" in read(base/"small4.log") and "COMPLETE 3 764" in read(base/"small3.log")
    assert "n=4 U=4 L=8 optimum=87247 fs" in read(base/"algorithm1-n4-degree3.log")
    groups={}
    for row in json.loads(read(base/"witnesses/large.json")):
        if "id" in row:groups[row["id"],row["k"]]=row["latency_fs"]
    assert groups=={(92,1):180538,(92,5):180538,(774,3):180538,(774,7):180538}
    print("1024 representatives, 8192 output rotations, 32 eligible representatives, 64 involutions, histogram",dict(fp))
    print("3173 completed restarts, 30 joint trials, 22 HDL netlists, 2376 exhaustive input comparisons")
    row=next(r for r in rec if r["name"]=="r2_152652_844301")
    tt=[int(v,16) for v in read(base/f"witnesses/{row['name']}.hex").splitlines()]
    inverse=[0]*256
    for i,v in enumerate(tt):inverse[v]=i
    print("new r=2 inverse truth-table properties [DU,L,dmin,r,involutive,FP]",properties(inverse,8))

if __name__=="__main__":coverage();campaign()
