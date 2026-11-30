#!/usr/bin/env python3
"""Load-aware NLDM static timing of a verified result file (independent of M1-M5).

Builds the full 8-bit S-box netlist (8 rotated copies of the generator cone,
coordinate-disjoint), maps every gate to the X1 cell of the NanGate 45 nm open
cell library (typical corner), computes real pin loads from fanout, propagates
rise/fall arrival times and slews through the liberty tables, assigns the
latest-arriving input to the fastest pin, and reports the worst output arrival.
Primary inputs are either ideal (slew 5 ps, no load effect: matches M1) or
driven by a BUF_X8 whose delay depends on the real fanout load.
"""
import sys, numpy as np
from pathlib import Path
import liberty as L, verify as V

CELL = {'INV':'INV_X1','NAND2':'NAND2_X1','NAND3':'NAND3_X1','NAND4':'NAND4_X1','OAI21':'OAI21_X1',
        'OAI22':'OAI22_X1','NOR2':'NOR2_X1','AND2':'AND2_X1','XNOR2':'XNOR2_X1','XOR2':'XOR2_X1'}
PINS = {'INV':[['A']],'NAND2':[['A1','A2']],'NAND3':[['A1','A2','A3']],'NAND4':[['A1','A2','A3','A4']],
        'NOR2':[['A1','A2']],'AND2':[['A1','A2']],'OAI21':[['B1','B2'],['A']],'OAI22':[['A1','A2'],['B1','B2']]}
LIB = None
def lib():
    global LIB
    if LIB is None:
        library = Path(__file__).resolve().parents[4]/'hardware/Nangate45/liberty/NangateOpenCellLibrary_typical.lib'
        LIB = L.parse(str(library), list(CELL.values())+['BUF_X8'])
    return LIB

def full_netlist(net, out):
    """8 rotated copies -> list of (type, inputs) with PI ids 0..7, returns gates, outputs"""
    gates=[]; outs=[]
    cone = sorted(V.cone(net,out))
    for i in range(8):
        mp={}
        for n in cone:
            typ,ins = net.gates[n-8]
            nins = tuple((k+i)%8 if k<8 else mp[k] for k in ins)
            mp[n] = 8+len(gates); gates.append((typ,nins))
        outs.append(mp[out])
    return gates, outs

def sta(gates, outs, pi_mode='ideal', out_load=1.6, pi_slew=0.005):
    lb = lib()
    n = 8+len(gates)
    fan = [[] for _ in range(n)]
    # pin assignment happens during propagation; for load use average pin cap of the cell
    for gi,(typ,ins) in enumerate(gates):
        cl = lb[CELL[typ]]
        avg = sum(cl['cap'].values())/len(cl['cap'])
        for k in ins: fan[k].append(avg)
    load = [sum(f) for f in fan]
    for o in outs: load[o] += out_load
    AR = np.zeros(n); AF = np.zeros(n); SR = np.full(n,pi_slew); SF = np.full(n,pi_slew)
    if pi_mode == 'buf':
        b = lb['BUF_X8']['arcs']['A']
        for j in range(8):
            AR[j] = b['cell_rise'](pi_slew, load[j]); AF[j] = b['cell_fall'](pi_slew, load[j])
            SR[j] = b['rise_transition'](pi_slew, load[j]); SF[j] = b['fall_transition'](pi_slew, load[j])
    for gi,(typ,ins) in enumerate(gates):
        g = 8+gi; cl = lb[CELL[typ]]; C = load[g]
        # assign pins: within each symmetric group, latest input -> pin with smallest delay
        groups = PINS[typ]
        if typ=='OAI21': grp_ins=[list(ins[:2]),[ins[2]]]
        elif typ=='OAI22': grp_ins=[list(ins[:2]),list(ins[2:])]
        else: grp_ins=[list(ins)]
        ar=af=0.0; sr=sf=0.0
        for pins, gin in zip(groups, grp_ins):
            def pin_speed(p):
                a=cl['arcs'][p]; return a['cell_rise'](0.02,C)+a['cell_fall'](0.02,C)
            pins_sorted = sorted(pins, key=pin_speed)
            gin_sorted = sorted(gin, key=lambda k: -max(AR[k],AF[k]))
            for p,k in zip(pins_sorted, gin_sorted):
                a = cl['arcs'][p]
                if a['sense']=='negative_unate':
                    r = AF[k]+a['cell_rise'](SF[k],C); f = AR[k]+a['cell_fall'](SR[k],C)
                    rs = a['rise_transition'](SF[k],C); fs = a['fall_transition'](SR[k],C)
                else:
                    r = AR[k]+a['cell_rise'](SR[k],C); f = AF[k]+a['cell_fall'](SF[k],C)
                    rs = a['rise_transition'](SR[k],C); fs = a['fall_transition'](SF[k],C)
                if r>ar: ar,sr=r,rs
                if f>af: af,sf=f,fs
        AR[g],AF[g],SR[g],SF[g]=ar,af,sr,sf
    worst = max(max(AR[o],AF[o]) for o in outs)
    area = sum(lb[CELL[t]]['area'] for t,_ in gates)/0.798
    return worst*1000, area, max(len(fan[j]) for j in range(8))

def main():
    res, libpath = sys.argv[1], sys.argv[2]
    lib4 = np.fromfile(libpath, dtype=V.REC)
    lines = {l.split()[0]: l.split()[1:] for l in open(res) if l.strip()}
    for key,name in (('C','S'),('D','S^-1')):
        if key not in lines: continue
        tree,_ = V.parse_tree(lines[key],0)
        net,out = V.build(lib4, tree)
        gates, outs = full_netlist(net,out)
        t1,area,fo = sta(gates,outs,'ideal')
        t2,_,_ = sta(gates,outs,'buf')
        print(f'{name}: NLDM STA (X1 cells, no buffering): ideal inputs {t1:.1f} ps, inputs via BUF_X8 {t2:.1f} ps (PI fanout {fo}); area {area:.1f} GE, {len(gates)} cells')

if __name__=='__main__':
    main()
