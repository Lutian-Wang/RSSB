from treeops import *
import random
from collections import Counter

@lru_cache(48)
def leaves(budget):
    seen={}
    for f in ORDER[:np.searchsorted(COST[ORDER],budget,side="right")]:
        for s in range(70):
            w=expand(s,int(f))
            if w not in seen:seen[w]=("L",s,int(f))
    return list(seen.items())

def set_cover(options,need,count):
    if not need:return [options[0][1]]*count if options else None
    choices={}
    for mask,node in options:
        m=mask&need
        if m==need:return [node]*count
        if m:choices.setdefault(m,node)
    if count<2:return None
    order=sorted(choices,key=int.bit_count,reverse=True)
    if count==2:
        for i,m in enumerate(order):
            rest=need^m
            for u in order[i+1:]:
                if rest&~u==0:return [choices[m],choices[u]]
    else:
        for i,m in enumerate(order):
            ans=set_cover([(v,choices[v]) for v in order[i+1:]],need^m,count-1)
            if ans:return [choices[m],*ans]
    return None

def search_gate(ones,zeros,budget):
    for gate in (3,8,6,4,5):
        child=leaves(budget-D[gate]);neg=(gate==8)
        if gate==6:
            for cv,c in child:
                if zeros&~cv:continue
                bad=cv&ones
                opts=[(v,node) for v,node in child if not(v&bad)]
                ab=set_cover(opts,zeros,2)
                if ab:return (gate,*ab,c)
        else:
            want,forbidden=(zeros,ones) if neg else (ones,zeros)
            opts=[((v if neg else M^v),node) for v,node in child
                  if (not(v&forbidden) if neg else not(forbidden&~v))]
            sol=set_cover(opts,want,AR[gate])
            if sol:return (gate,*sol)
    return None

def improve(t,goal,seed=0):
    rng=random.Random(seed);target=value(t)
    for turn in range(50):
        if delay(t)<=goal:return t
        options=list(paths(t));rng.shuffle(options)
        options.sort(key=len,reverse=True)
        changed=False
        for path in options:
            q=at(t,path);b=goal-sum(D[at(t,path[:i])[0]] for i in range(len(path)))
            if delay(q)<=b or b>93000:continue
            v0,v1=forced(t,path,0),forced(t,path,M);care=v0^v1;ones=(target^v0)&care;zeros=care^ones
            match=next(solve_leaf(care,ones,b),None)
            if match is None:match=search_gate(ones,zeros,b)
            if match is None:continue
            t=replace(t,path,match);assert value(t)==target
            print("replaced",path,delay(q),delay(match),flush=True);changed=True;break
        if not changed:return t
    return t

if __name__=="__main__":
    defs=[(PKG/"04_rssb_inversion/out/id774_182.654.res",180538,"inversion/repair774.res"),
          (PKG/"03_joint_search/results/rs158_fwd/result.res",152652,"joint/repair158.res"),
          (PKG/"03_joint_search/results/rs181_invol/result.res",175773,"joint/repair181.res")]
    for src,b,name in defs:
        t=reads(src);ans=improve(t,b);print(name,delay(t),delay(ans),flush=True)
        if delay(ans)<=b:
            (BASE/name).write_text(src.read_text().splitlines()[0]+"\nC "+serial(ans)+"\n")
