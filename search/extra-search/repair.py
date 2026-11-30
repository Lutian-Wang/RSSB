from treeops import *
import json,random

def repair(t,budget,seed):
    target=value(t);rng=random.Random(seed)
    for _ in range(8):
        if delay(t)<=budget:return t
        work=list(paths(t));rng.shuffle(work);moved=False
        for path in work:
            q=at(t,path)
            b=budget-sum(D[at(t,path[:i])[0]] for i in range(len(path)))
            if delay(q)<=b:continue
            r0,r1=forced(t,path,0),forced(t,path,M)
            care=r0^r1;wanted=(r0^target)&care
            opts=list(solve_leaf(care,wanted,b))
            if opts:
                cand=rng.choice(opts);t=replace(t,path,cand);moved=True
                assert value(t)==target
                break
        if not moved:break
    return t

if __name__=="__main__":
    inv=PKG/"04_rssb_inversion"; joint=PKG/"03_joint_search/results"
    jobs=[]
    for row in json.loads((BASE/"inversion/screen.json").read_text()):
        for f in (inv/"out").glob(f"id{row['id']}_*.res"): jobs.append((f,180538,"inversion",str(row['id'])))
    for name,bound in [("rs158_fwd",152652),("rs181_invol",175773),("rs153_fwd",150003)]:
        jobs.append((joint/name/"result.res",bound,"joint",name))
    for f,bound,kind,name in jobs:
        original=reads(f);best=delay(original)
        for repeat in range(16):
            t=repair(original,bound,repeat);best=min(best,delay(t))
            if delay(t)<=bound:
                (BASE/kind).mkdir(exist_ok=True)
                (BASE/kind/f"repair_{name}_{bound}.res").write_text(f.read_text().splitlines()[0]+"\nC "+serial(t)+"\n")
                break
        print(name,delay(original),bound,best,flush=True)
