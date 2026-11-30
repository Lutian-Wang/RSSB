#!/usr/bin/env python3
"""Simulate a structural NanGate netlist emitted by verify.py and compare with an
S-box table (independent check of the emitted Verilog). usage: simv.py net.v result.res [inv]"""
import sys, re
F = {'INV':lambda p:1-p['A'],'NAND2':lambda p:1-(p['A1']&p['A2']),'NAND3':lambda p:1-(p['A1']&p['A2']&p['A3']),
     'NAND4':lambda p:1-(p['A1']&p['A2']&p['A3']&p['A4']),'NOR2':lambda p:1-(p['A1']|p['A2']),
     'OAI21':lambda p:1-((p['B1']|p['B2'])&p['A']),'OAI22':lambda p:1-((p['A1']|p['A2'])&(p['B1']|p['B2'])),
     'AND2':lambda p:p['A1']&p['A2']}
txt=open(sys.argv[1]).read()
inst=re.findall(r'(\w+)_X1 \w+ \((.*?)\);',txt)
outs=dict(re.findall(r'assign y\[(\d)\] = (\w+);',txt))
S=[int(v) for v in [l for l in open(sys.argv[2]) if l.startswith('S ')][0].split()[1:]]
if len(sys.argv)>3:
    Si=[0]*256
    for x in range(256): Si[S[x]]=x
    S=Si
gates=[]
for typ,conns in inst:
    pins=dict(re.findall(r'\.(\w+)\(([^)]+)\)',conns)); gates.append((typ,pins))
bad=0
for x in range(256):
    v={f'x[{j}]':(x>>j)&1 for j in range(8)}
    pend=list(gates)
    while pend:
        rest=[]
        for typ,pins in pend:
            ins={p:n for p,n in pins.items() if p!='ZN'}
            if all(n in v for n in ins.values()):
                v[pins['ZN']]=F[typ]({p:v[n] for p,n in ins.items()})
            else: rest.append((typ,pins))
        assert len(rest)<len(pend); pend=rest
    y=sum(v[outs[str(i)]]<<i for i in range(8))
    bad+= y!=S[x]
print(f'{sys.argv[1]}: {len(gates)} cells, mismatches vs table: {bad}/256')
