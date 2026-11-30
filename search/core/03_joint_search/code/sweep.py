#!/usr/bin/env python3
"""Run coevo over (latency budget, skeleton pattern) combinations in parallel."""
import subprocess, sys, os, itertools, json, time
from concurrent.futures import ThreadPoolExecutor

D = {'INV':22.048,'NAND2':27.886,'NAND3':34.767,'NAND4':44.487,'OAI21':32.651,'OAI22':54.596,'NOR2':40.650}
AR = {'INV':1,'NAND2':2,'NAND3':3,'NAND4':4,'OAI21':3,'OAI22':4,'NOR2':2}

def shape(pattern):
    if not pattern: return 'L'
    g = pattern[0]; c = shape(pattern[1:])
    return f'{g}(' + ','.join([c]*AR[g]) + ')'
def leaves(pattern):
    n=1
    for g in pattern: n*=AR[g]
    return n

def run(job):
    T, pat, seed, iters, extra = job
    tag = f"T{T}_{'-'.join(pat)}_s{seed}" + (('_'+extra['tag']) if 'tag' in extra else '')
    out = f'runs/sw_{tag}.res'
    env = dict(os.environ); env.update({'SHAPE':shape(pat),'L0':'300','L1':'3000','T0':'3000','T1':'1','CPS':'5'})
    for k,v in extra.items():
        if k!='tag': env[k]=str(v)
    useinv = extra.get('INV','0')
    t0=time.time()
    p = subprocess.run(['./coevo','lib_LN_c0.bin',str(T),'2,3,4,5,6,7,8',str(iters),str(seed),out,str(useinv)],
                       env=env, capture_output=True, text=True)
    res = p.stdout.strip().splitlines()[-1] if p.stdout.strip() else 'ERR'
    line = json.dumps({'T':T,'pattern':'-'.join(pat),'leafbud':round(T-sum(D[g] for g in pat),3),
                       'leaves':leaves(pat),'seed':seed,'iters':iters,'result':res,'file':out,
                       'sec':round(time.time()-t0),'extra':extra})
    with open('runs/sweep.jsonl','a') as fh: fh.write(line+'\n')
    print(line, flush=True)

if __name__=='__main__':
    spec = json.load(open(sys.argv[1]))
    jobs=[]
    for T in spec['T']:
        for pat in spec['patterns']:
            lb = T - sum(D[g] for g in pat)
            if lb < -1e-9 or leaves(pat) > spec.get('maxleaves',400): continue
            for s in spec['seeds']:
                jobs.append((T, pat, s, spec['iters'], spec.get('extra',{})))
    print(f'{len(jobs)} jobs', flush=True)
    with ThreadPoolExecutor(spec.get('par',2)) as ex:
        list(ex.map(run, jobs))
