#!/usr/bin/env python3
"""Structural Verilog (NanGate FreePDK45 cells, X1 drive) for the S-box netlists of the paper,
plus a self-checking testbench per module.

Input formats
  rs8   : generator netlist of an 8-bit rotation-symmetric S-box ('wN = CELL(args)', 'OUT wN');
          copy i reads input wire k <- x[(k+i) mod 8] and drives y[i]
  coord : 'COORD i g=.. arrival=.. inputs: v0=xa ... out=wN' blocks (5/6/7-bit S-boxes, one netlist per output)
  stmts : published gate lists of Bilgin et al. (XOR/AND/NOT statements, see eval_bilgin_latencies.py),
          mapped as published: every XOR -> XOR2, every AND -> AND2, every NOT -> INV, multi-input XOR/AND as
          the arrival-balanced binary trees of the latency evaluation

Pin mapping (NanGate):  INV_X1 A->ZN; NAND2/3/4_X1 A1..->ZN; NOR2_X1 A1,A2->ZN; AND2_X1 A1,A2->ZN;
  OAI21_X1 ZN=!(A&(B1|B2)), our OAI21(a,b,c)=!((a|b)&c) -> B1=a,B2=b,A=c;
  OAI22_X1 ZN=!((A1|A2)&(B1|B2)), our OAI22(a,b,c,d) -> A1=a,A2=b,B1=c,B2=d;  XOR2_X1 A,B->Z.
The cell-delay model ignores the pin; STA does not, so the pin choice above is a fixed, documented convention.
"""
import re, sys, os, heapq, numpy as np

D = {'INV': 22.048, 'NAND2': 27.886, 'NAND3': 34.767, 'NAND4': 44.487, 'OAI21': 32.651, 'OAI22': 54.596,
     'NOR2': 40.650, 'AND2': 40.171, 'XOR2': 73.019}
F = {'INV': lambda v: ~v[0], 'NAND2': lambda v: ~(v[0] & v[1]), 'NAND3': lambda v: ~(v[0] & v[1] & v[2]),
     'NAND4': lambda v: ~(v[0] & v[1] & v[2] & v[3]), 'OAI21': lambda v: ~((v[0] | v[1]) & v[2]),
     'OAI22': lambda v: ~((v[0] | v[1]) & (v[2] | v[3])), 'NOR2': lambda v: ~(v[0] | v[1]),
     'AND2': lambda v: v[0] & v[1], 'XOR2': lambda v: v[0] ^ v[1]}
AREA_UM2 = {'INV': 0.532, 'NAND2': 0.798, 'NAND3': 1.064, 'NAND4': 1.33, 'NOR2': 0.798, 'OAI21': 1.064,
            'OAI22': 1.33, 'AND2': 1.064, 'XOR2': 1.596}   # NanGate X1 cell areas (check against your .lib)

def inst(typ, name, ins, out):
    if typ == 'INV':   pins = [('A', ins[0])]; o = 'ZN'
    elif typ in ('NAND2', 'NAND3', 'NAND4', 'NOR2', 'AND2'): pins = [(f'A{i+1}', s) for i, s in enumerate(ins)]; o = 'ZN'
    elif typ == 'OAI21': pins = [('B1', ins[0]), ('B2', ins[1]), ('A', ins[2])]; o = 'ZN'
    elif typ == 'OAI22': pins = [('A1', ins[0]), ('A2', ins[1]), ('B1', ins[2]), ('B2', ins[3])]; o = 'ZN'
    elif typ == 'XOR2':  pins = [('A', ins[0]), ('B', ins[1])]; o = 'Z'
    else: raise ValueError(typ)
    return f'  {typ}_X1 {name} (' + ', '.join(f'.{p}({s})' for p, s in pins) + f', .{o}({out}));'

class Design:
    """flat gate list: gates = [(out_net, type, [in_nets])], inputs x[0..n-1], outputs y[0..m-1] -> nets"""
    def __init__(self, name, n, m):
        self.name, self.n, self.m, self.gates, self.outs = name, n, m, [], [None] * m
    def simulate(self):
        N = 1 << self.n; X = np.arange(N)
        v = {f'x[{j}]': ((X >> j) & 1).astype(bool) for j in range(self.n)}
        for o, t, ins in self.gates: v[o] = F[t]([v[s] for s in ins])
        S = np.zeros(N, int)
        for i, net in enumerate(self.outs): S |= v[net].astype(int) << i
        return S
    def latency(self):
        a = {f'x[{j}]': 0.0 for j in range(self.n)}
        for o, t, ins in self.gates: a[o] = max(a[s] for s in ins) + D[t]
        return max(a[o] for o in self.outs)
    def stats(self):
        fo = {}
        for o, t, ins in self.gates:
            for s in ins: fo[s] = fo.get(s, 0) + 1
        inp = max(fo.get(f'x[{j}]', 0) for j in range(self.n))
        internal = max([c for s, c in fo.items() if not s.startswith('x[')] or [0])
        area = sum(AREA_UM2[t] for _, t, _ in self.gates) / AREA_UM2['NAND2']
        return len(self.gates), inp, internal, area
    def verilog(self):
        nets = [o for o, _, _ in self.gates]
        L = [f'// {self.name}: {len(self.gates)} cells, latency under M1-M5 {self.latency():.3f} ps',
             f'module {self.name} (input [{self.n-1}:0] x, output [{self.m-1}:0] y);']
        for i in range(0, len(nets), 12): L.append('  wire ' + ', '.join(nets[i:i+12]) + ';')
        for k, (o, t, ins) in enumerate(self.gates): L.append(inst(t, f'g{k}', ins, o))
        for i, net in enumerate(self.outs): L.append(f'  assign y[{i}] = {net};')
        L.append('endmodule'); return '\n'.join(L) + '\n'
    def testbench(self, S):
        N = 1 << self.n; w = self.n
        L = [f'`timescale 1ns/1ps', f'module tb_{self.name};', f'  reg [{w-1}:0] x; wire [{w-1}:0] y; integer i, err;',
             f'  reg [{w-1}:0] exp [0:{N-1}];', f'  {self.name} dut(.x(x), .y(y));', '  initial begin']
        for i in range(N): L.append(f'    exp[{i}] = {w}\'d{int(S[i])};')
        L += ['    err = 0;', f'    for (i = 0; i < {N}; i = i + 1) begin x = i; #1;',
              '      if (y !== exp[i]) begin err = err + 1; $display("MISMATCH x=%0d y=%0d exp=%0d", i, y, exp[i]); end',
              '    end', f'    if (err == 0) $display("PASS {self.name}"); else $display("FAIL {self.name}: %0d errors", err);',
              '    $finish;', '  end', 'endmodule']
        return '\n'.join(L) + '\n'

def load_rs8(path, name):
    gates, out = [], None
    for l in open(path):
        l = l.strip()
        if l.startswith('OUT'): out = l.split()[1]
        m = re.match(r'(\w+)\s*=\s*(\w+)\((.*)\)', l)
        if m: gates.append((m.group(1), m.group(2), m.group(3).split(',')))
    # cone of the output only
    by = {g[0]: g for g in gates}; keep, st = set(), [out]
    while st:
        s = st.pop()
        if s in keep or s not in by: continue
        keep.add(s); st.extend(by[s][2])
    gates = [g for g in gates if g[0] in keep]
    d = Design(name, 8, 8)
    for i in range(8):
        ren = lambda s: f'x[{(int(s[1:]) + i) % 8}]' if s.startswith('x') else f'c{i}_{s}'
        for o, t, ins in gates: d.gates.append((ren(o), t, [ren(s) for s in ins]))
        d.outs[i] = ren(out)
    return d

def load_coord(path, name):
    lines = open(path).read().splitlines()
    n = int(re.search(r'n=(\d+)', lines[0]).group(1))
    d = Design(name, n, n); cur = None
    for l in lines[2:]:
        m = re.match(r'COORD (\d+) g=\w+ arrival=[\d.]+ inputs: (.*) out=(\w+)', l.strip())
        if m:
            cur = int(m.group(1)); vmap = dict(p.split('=') for p in m.group(2).split())
            ren = lambda s, c=cur, vm=vmap: f'x[{vm[s][1:]}]' if s in vm else f'c{c}_{s}'
            d.outs[cur] = ren(m.group(3)); continue
        m = re.match(r'(\w+)\s*=\s*(\w+)\((.*)\)', l.strip())
        if m and cur is not None: d.gates.append((ren(m.group(1)), m.group(2), [ren(s) for s in m.group(3).split(',')]))
    return d

def load_stmts(stmts, m, name):
    d = Design(name, m, m); arr = {f'x{i}': 0.0 for i in range(m)}; net = {f'x{i}': f'x[{i}]' for i in range(m)}; k = [0]
    def new(t, ins):
        o = f'n{k[0]}'; k[0] += 1; d.gates.append((o, t, ins)); return o
    for lhs, op, args in stmts:
        if op == 'MOV': arr[lhs] = arr[args[0]]; net[lhs] = net[args[0]]
        elif op == 'NOT': net[lhs] = new('INV', [net[args[0]]]); arr[lhs] = arr[args[0]] + D['INV']
        else:
            cell = 'XOR2' if op == 'XOR' else 'AND2'
            h = [(arr[a], i, net[a]) for i, a in enumerate(args)]; heapq.heapify(h); c = len(args)
            while len(h) > 1:
                ta, _, na = heapq.heappop(h); tb, _, nb = heapq.heappop(h)
                heapq.heappush(h, (max(ta, tb) + D[cell], c, new(cell, [na, nb]))); c += 1
            arr[lhs], _, net[lhs] = h[0]
    for i in range(m): d.outs[i] = net[f'y{i}']
    return d

if __name__ == '__main__':
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    designs = []
    for spec in sys.argv[2:]:
        kind, name, path = spec.split(':', 2)
        if kind == 'rs8': designs.append(load_rs8(path, name))
        elif kind == 'coord': designs.append(load_coord(path, name))
        elif kind == 'bilgin':
            sys.path.insert(0, os.path.dirname(path)); import eval_bilgin_latencies as B
            var, m = name.split('/'); designs.append(load_stmts(B.parse_stmts(getattr(B, var)), int(m), var.replace('c_', 'bilgin_')))
    with open(os.path.join(out, 'summary.tsv'), 'w') as fs:
        fs.write('module\tbits\tcells\tmodel_latency_ps\tmax_input_fanout\tmax_internal_fanout\tarea_GE_unit_drive\tDU\tL\n')
        for d in designs:
            S = d.simulate(); n = d.n; N = 1 << n; X = np.arange(N)
            pc = np.array([bin(i).count('1') & 1 for i in range(N)]); H = 1 - 2 * pc[np.bitwise_and.outer(X, X)]
            du = max(np.bincount(S ^ S[X ^ a], minlength=N).max() for a in range(1, N)) if len(set(S)) == N else -1
            Lm = max(np.abs(H @ (1 - 2 * pc[S & u])).max() for u in range(1, N))
            cells, fi, fint, area = d.stats()
            open(os.path.join(out, d.name + '.v'), 'w').write(d.verilog())
            open(os.path.join(out, 'tb_' + d.name + '.v'), 'w').write(d.testbench(S))
            fs.write(f'{d.name}\t{n}\t{cells}\t{d.latency():.3f}\t{fi}\t{fint}\t{area:.1f}\t{du}\t{Lm}\n')
            print(f'{d.name:28s} n={n} cells={cells:4d} latency={d.latency():.3f} in_fanout={fi} int_fanout={fint} area={area:.1f} GE DU={du} L={Lm}')
