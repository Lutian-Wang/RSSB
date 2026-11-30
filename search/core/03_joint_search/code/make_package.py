#!/usr/bin/env python3
"""Collect verified designs into results/ with S-box tables, netlists and reports."""
import os, subprocess, shutil, json, sys

DESIGNS = json.load(open('designs.json'))
os.makedirs('results', exist_ok=True)
rows = []
for d in DESIGNS:
    name, res, T = d['name'], d['file'], d['T']
    out = f'results/{name}'; os.makedirs(out, exist_ok=True)
    shutil.copy(res, f'{out}/result.res')
    v = subprocess.run(['python3','verify.py',res,'lib_LN_c0.bin',str(T),f'{out}/{name}.v',name],capture_output=True,text=True,check=True).stdout
    s = subprocess.run(['python3','sta.py',res,'lib_LN_c0.bin'],capture_output=True,text=True,check=True).stdout
    sim = subprocess.run(['python3','simv.py',f'{out}/{name}.v',res],capture_output=True,text=True,check=True).stdout
    if os.path.exists(f'{out}/{name}_inv.v'):
        sim += subprocess.run(['python3','simv.py',f'{out}/{name}_inv.v',res,'inv'],capture_output=True,text=True,check=True).stdout
    S = [int(x) for x in open(res).readline().split()[1:]]
    with open(f'{out}/sbox.txt','w') as fh:
        fh.write(f'# {name}: S(x) for x = 0x00..0xFF (row = high nibble)\n')
        for r in range(16): fh.write(' '.join(f'{S[16*r+c]:02x}' for c in range(16))+'\n')
        fh.write('# rotation-symmetric: S(rotl(x,1)) = rotl(S(x),1); y[i] = f(rotr(x,i))\n')
    with open(f'{out}/report.txt','w') as fh: fh.write(v+s+sim)
    print(f'== {name}\n{v}{s}{sim}')
