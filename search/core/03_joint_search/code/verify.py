#!/usr/bin/env python3
"""Independent verification of a result file produced by coevo/rwalk.

Re-derives everything from scratch:
  * expands every leaf (4-var library function on a 4-subset) into cells via the
    library recipes, builds a gate-level netlist for the generator f (and g for
    the inverse when present), merging identical gates (structural hashing);
  * simulates the netlist on all 256 inputs and checks it equals S(x)_0;
  * checks S is a permutation and rotation-symmetric (all coordinates are
    rotations of f), so the netlist for coordinate i is the same netlist with
    inputs rotated;
  * computes latency under M1-M5 (constant cell delays, explicit INV, no
    constants) by topological arrival times;
  * computes DU, NL, algebraic degree, fixed points of S (and of S^-1);
  * optionally writes a Verilog netlist of the full 8-bit S-box.
"""
import sys, itertools
import numpy as np

D = {'INV':22.048,'NAND2':27.886,'NAND3':34.767,'NAND4':44.487,'OAI21':32.651,
     'OAI22':54.596,'NOR2':40.650,'AND2':40.171,'XNOR2':57.604,'XOR2':73.019}
GN = ['IN','CONST','INV','NAND2','NAND3','NAND4','OAI21','OAI22','NOR2','AND2','XNOR2','XOR2']
REC = np.dtype([('t','<i4'),('g','u1'),('a','<u2'),('b','<u2'),('c','<u2'),('d','<u2')])
SUBS = [s for s in itertools.combinations(range(8),4)]

class Netlist:
    def __init__(self):
        self.gates = []          # (type, (inputs...))  inputs are node ids; ids <8 are primary inputs
        self.key = {}
    def add(self, typ, ins):
        if typ in ('NAND2','NAND3','NAND4','NOR2','AND2','XNOR2','XOR2'):
            ins = tuple(sorted(ins))
        elif typ == 'OAI21':
            ins = tuple(sorted(ins[:2])) + (ins[2],)
        elif typ == 'OAI22':
            a = tuple(sorted(ins[:2])); b = tuple(sorted(ins[2:]))
            ins = a + b if a <= b else b + a
        k = (typ, ins)
        if k in self.key: return self.key[k]
        nid = 8 + len(self.gates)
        self.gates.append(k); self.key[k] = nid
        return nid

def leaf_net(lib, net, sub, f, cache):
    """expand 4-var function f on subset sub; returns node id"""
    def rec(h):
        if (sub,h) in cache: return cache[(sub,h)]
        r = lib[h]; g = GN[r['g']]
        a,b,c,d = int(r['a']),int(r['b']),int(r['c']),int(r['d'])
        if g == 'IN': nid = SUBS[sub][a]
        elif g == 'CONST': raise ValueError('constant in recipe')
        elif g == 'INV': nid = net.add('INV',(rec(a),))
        elif g in ('NAND2','NOR2','AND2','XNOR2','XOR2'): nid = net.add(g,(rec(a),rec(b)))
        elif g in ('NAND3','OAI21'): nid = net.add(g,(rec(a),rec(b),rec(c)))
        elif g in ('NAND4','OAI22'): nid = net.add(g,(rec(a),rec(b),rec(c),rec(d)))
        else: raise ValueError(g)
        cache[(sub,h)] = nid
        return nid
    return rec(f)

def parse_tree(tokens, pos):
    t = tokens[pos]
    if t == 'L':
        return ('L', int(tokens[pos+1]), int(tokens[pos+2])), pos+3
    g = GN[int(tokens[pos+1])]; pos += 2
    ar = {'INV':1,'NAND2':2,'NOR2':2,'AND2':2,'XNOR2':2,'XOR2':2,'NAND3':3,'OAI21':3,'NAND4':4,'OAI22':4}[g]
    ch = []
    for _ in range(ar):
        c, pos = parse_tree(tokens, pos); ch.append(c)
    return (g, ch), pos

def build(lib, tree):
    net = Netlist(); cache = {}
    def rec(t):
        if t[0] == 'L': return leaf_net(lib, net, t[1], t[2], cache)
        return net.add(t[0], tuple(rec(c) for c in t[1]))
    out = rec(tree)
    return net, out

def simulate(net, out, rot=0):
    """returns list of 256 output bits; rot: inputs rotated so that input j of
    the netlist reads x bit (j - rot) mod 8, i.e. computes f(rotr(x, rot))"""
    vals = {}
    X = np.arange(256)
    for j in range(8):
        vals[j] = ((X >> ((j + rot) % 8)) & 1).astype(bool)
    for i,(typ,ins) in enumerate(net.gates):
        v = [vals[k] for k in ins]
        if typ=='INV': r = ~v[0]
        elif typ=='NAND2': r = ~(v[0]&v[1])
        elif typ=='NAND3': r = ~(v[0]&v[1]&v[2])
        elif typ=='NAND4': r = ~(v[0]&v[1]&v[2]&v[3])
        elif typ=='OAI21': r = ~((v[0]|v[1])&v[2])
        elif typ=='OAI22': r = ~((v[0]|v[1])&(v[2]|v[3]))
        elif typ=='NOR2': r = ~(v[0]|v[1])
        elif typ=='AND2': r = v[0]&v[1]
        elif typ=='XNOR2': r = ~(v[0]^v[1])
        elif typ=='XOR2': r = v[0]^v[1]
        vals[8+i] = r
    return vals[out].astype(int)

def arrival(net, out):
    at = {j:0.0 for j in range(8)}
    for i,(typ,ins) in enumerate(net.gates):
        at[8+i] = max(at[k] for k in ins) + D[typ]
    # critical path
    path=[]; n=out
    while n>=8:
        typ,ins = net.gates[n-8]; path.append(typ)
        n = max(ins, key=lambda k: at[k])
    return at[out], list(reversed(path)), at

def cone(net, out):
    seen=set(); st=[out]
    while st:
        n=st.pop()
        if n<8 or n in seen: continue
        seen.add(n); st.extend(net.gates[n-8][1])
    return seen

def du(S):
    S=np.array(S); m=0
    for a in range(1,256):
        m=max(m,np.bincount(S^S[np.arange(256)^a],minlength=256)[1:].max())
    return m
def walsh_max(S):
    S=np.array(S); X=np.arange(256); m=0
    H=np.array([[(-1)**bin(u&x).count('1') for x in range(256)] for u in range(256)])
    pc=np.array([bin(i).count('1')&1 for i in range(256)])
    for u in range(1,256):
        f=1-2*pc[S&u]
        m=max(m,np.abs(H@f).max())
    return int(m)
def degree_min(S):
    S=np.array(S); md=99
    for u in range(1,256):
        a=np.array([bin(int(S[x])&u).count('1')&1 for x in range(256)],dtype=np.uint8)
        for i in range(8):
            for x in range(256):
                if x>>i&1: a[x]^=a[x^(1<<i)]
        d=max(bin(x).count('1') for x in range(256) if a[x])
        md=min(md,d)
    return md

def rotl(x,k): k%=8; return ((x<<k)|(x>>(8-k)))&0xFF
def rotr(x,k): k%=8; return ((x>>k)|(x<<(8-k)))&0xFF

def verilog(net, out, name, fh, header=''):
    """Structural NanGate45 netlist of the full 8-bit S-box: coordinate i is the
    generator cone with inputs rotated (y[i] = f(rotr(x,i))); coordinates share no cells."""
    PIN = {'INV':['A'],'NAND2':['A1','A2'],'NAND3':['A1','A2','A3'],'NAND4':['A1','A2','A3','A4'],
           'NOR2':['A1','A2'],'AND2':['A1','A2'],'XNOR2':['A','B'],'XOR2':['A','B'],
           'OAI21':['B1','B2','A'],'OAI22':['A1','A2','B1','B2']}
    OUT = {'AND2':'ZN'}
    fh.write(header)
    fh.write(f'module {name} (x, y);\n  input [7:0] x;\n  output [7:0] y;\n')
    cn = sorted(cone(net,out))
    for i in range(8):
        fh.write('  wire ' + ', '.join(f'c{i}_{n}' for n in cn) + ';\n')
    for i in range(8):
        for n in cn:
            typ,ins = net.gates[n-8]
            def nm(k): return f'x[{(k+i)%8}]' if k<8 else f'c{i}_{k}'
            conns = ', '.join(f'.{p}({nm(k)})' for p,k in zip(PIN[typ],ins))
            fh.write(f'  {typ}_X1 u{i}_{n} ({conns}, .ZN(c{i}_{n}));\n')
        fh.write(f'  assign y[{i}] = c{i}_{out};\n')
    fh.write('endmodule\n')

def main():
    res, libpath = sys.argv[1], sys.argv[2]
    T = float(sys.argv[3]) if len(sys.argv)>3 else None
    lib = np.fromfile(libpath, dtype=REC)
    lines = {l.split()[0]: l.split()[1:] for l in open(res) if l.strip()}
    S = [int(v) for v in lines['S']]
    assert sorted(S)==list(range(256)), 'S not a permutation'
    for x in range(256):
        assert S[rotl(x,1)]==rotl(S[x],1), 'S not rotation-symmetric'
    Sinv=[0]*256
    for x in range(256): Sinv[S[x]]=x
    report = {}
    for key, tab in (('C',S),('D',Sinv)):
        if key not in lines: continue
        tree,_ = parse_tree(lines[key],0)
        net,out = build(lib, tree)
        # generator check and full S-box check through rotated netlists
        for i in range(8):
            y = simulate(net,out,rot=i)
            want = np.array([(tab[x]>>i)&1 for x in range(256)])
            # coordinate i of S is f(rotr(x,i)); netlist with input j <- x bit (j+i)%8 computes f(rotr(x,i))
            assert (y==want).all(), f'netlist mismatch coord {i} ({key})'
        lat, path, at = arrival(net,out)
        nc = len(cone(net,out))
        report[key]=(lat,path,nc)
        if T is not None: assert lat <= T+1e-6, f'latency {lat} > {T}'
    d = du(S); mw = walsh_max(S); deg = degree_min(S)
    fp = sum(1 for x in range(256) if S[x]==x)
    inv = all(S[S[x]]==x for x in range(256))
    print(f'permutation: yes, rotation-symmetric: yes, involution: {"yes" if inv else "no"}, fixed points: {fp}')
    print(f'DU={d}  max|W|={mw}  NL={128-mw//2}  min algebraic degree={deg}')
    for key,(lat,path,nc) in report.items():
        lbl = 'S' if key=='C' else 'S^-1'
        print(f'{lbl}: latency {lat:.3f} ps (M1-M5), cells per coordinate {nc}, x8 = {8*nc}; critical path: {"-".join(path)}')
    if len(sys.argv)>4:
        tree,_ = parse_tree(lines['C'],0); net,out = build(lib, tree)
        with open(sys.argv[4],'w') as fh: verilog(net,out,sys.argv[5] if len(sys.argv)>5 else 'sbox',fh)
        if 'D' in lines:
            tree,_ = parse_tree(lines['D'],0); net,out = build(lib, tree)
            with open(sys.argv[4].replace('.v','_inv.v'),'w') as fh: verilog(net,out,(sys.argv[5] if len(sys.argv)>5 else 'sbox')+'_inv',fh)
    return 0

if __name__=='__main__':
    main()
