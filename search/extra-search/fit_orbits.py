from treeops import *
import subprocess
from functools import lru_cache
source=PKG/"03_joint_search/results/rs181_invol/result.res"
dir=BASE/"joint";scratch=dir/"orbit-fit";scratch.mkdir(exist_ok=True)
tree=reads(source)
def turn(t):
    if t[0]!="L":return(t[0],*(turn(c) for c in t[1:]))
    old=SUB[t[1]];pins=[(i+1)%8 for i in old];s=SUB.index(tuple(sorted(pins)));word=0
    for x in range(256):
        k=sum(((x>>pin)&1)<<i for i,pin in enumerate(pins))
        if (t[2]>>k)&1:word|=1<<XY[s][x]
    return("L",s,word)
warms=[]
for j,t in enumerate((tree,turn(tree))):
    w=scratch/f"warm{j}.res";w.write_text("warm\nC "+serial(t)+"\n");warms.append(w)
targets=[list(map(int,l.split()))[1:] for l in (dir/"rs181_invol.targets").read_text().splitlines()]
@lru_cache(None)
def fit(tt,j):
    seed=112301+int(tt[24:40],2)
    dest=scratch/f"g{j}_{int(tt,2):064x}.res"
    cmd=[BASE/"fit.exe",LIB,175773,"666",tt,seed,0,8,1600000,warms[j],dest]
    p=subprocess.run(list(map(str,cmd)),capture_output=True,text=True,check=True)
    with (scratch/"attempts.log").open("a") as f:
        for line in p.stdout.splitlines():f.write(f"{dest.stem} {line}\n")
    return reads(dest) if dest.exists() else None
for i,s in enumerate(targets):
    trees=[]
    for j in range(2):
        tt="".join(str((x>>j)&1) for x in s);ans=fit(tt,j)
        if ans is None:break
        trees.append(ans)
    if len(trees)==2:
        outfile=dir/f"staged175_{i}.res"
        outfile.write_text("S "+" ".join(map(str,s))+"\n"+"\n".join(f"C{j} "+serial(t) for j,t in enumerate(trees))+"\n")
        print("HIT",i,flush=True)
    print("target",i,"coordinates fitted",len(trees),flush=True)
