#!/usr/bin/env python3
"""Rebuild gate-level circuits for 5-variable functions from the exact library (lib5 output) and verify
S-boxes built from them, independently of the search programs.
A function f with library time t is decomposed as cell(operands) with operand times <= t - d(cell),
recursively down to the inputs.  The verifier then simulates the netlist, recomputes the M1-M5 latency by
arrival-time propagation, and recomputes bijectivity, DU, linearity, NL and algebraic degree.
usage: recon5.py lib.bin Tmax_of_lib spec.txt [out_netlist.txt]
spec: line 'N n', then n lines 'C i g=<hex 5-var truth table> vars=<5 digits>'  (coordinate i = g on those inputs)
      or one line 'RS g=<hex> vars=<5 digits>' (rotation symmetric: S(x)_i = g on rotr(x,i))"""
import sys, numpy as np
D = {'INV': 22048, 'NAND2': 27886, 'NAND3': 34767, 'NAND4': 44487, 'OAI21': 32651, 'OAI22': 54596, 'NOR2': 40650}
VARS = [0xAAAAAAAA, 0xCCCCCCCC, 0xF0F0F0F0, 0xFF00FF00, 0xFFFF0000]
FULL = 0xFFFFFFFF
def load(path, tmax):
    d = np.fromfile(path, dtype=np.uint32).reshape(-1, 2)
    f = d[:, 0].astype(np.int64); t = d[:, 1].astype(np.int64)
    full = t <= tmax - D['NAND2']                 # levels in which every function is listed
    o = np.argsort(f, kind='stable'); f, t, full = f[o], t[o], full[o]
    return f, t, full
class Lib:
    def __init__(s, path, tmax):
        s.f, s.t, s.full = load(path, tmax)
        s.ff, s.ft = s.f[s.full], s.t[s.full]
        o = np.argsort(s.ft, kind='stable'); s.of, s.ot = s.ff[o], s.ft[o]     # full-level functions by time
        s.memo = {}
    def time(s, f):
        i = np.searchsorted(s.f, f)
        return int(s.t[i]) if i < len(s.f) and s.f[i] == f else None
    def upto(s, tm): return s.of[:np.searchsorted(s.ot, tm, side='right')]
    def decomp(s, f, t):
        """return (cell, operands) with every operand in a full level of time <= t - d(cell)"""
        m = FULL ^ f
        for v in VARS:
            if f == v and t == 0: return ('IN', [])
        A = s.upto(t - D['INV'])
        if len(A) and (A == m).any(): return ('INV', [m])
        A = s.upto(t - D['NAND2'])
        if len(A):
            K = A[(A & m) == m]
            for a in K.tolist():
                h = K[(K & a) == m]
                if len(h): return ('NAND2', [a, int(h[0])])
        A = s.upto(t - D['NOR2'])
        if len(A):
            K = A[(A & f) == 0]                     # a | b = ~f = m  <=>  a, b inside m, union m
            for a in K.tolist():
                h = K[(K | a) == m]
                if len(h): return ('NOR2', [a, int(h[0])])
        A = s.upto(t - D['OAI21'])
        if len(A):
            K = A[(A & m) == m]
            for c in K.tolist():
                allowed = m | (FULL ^ c)
                P = A[(A & (FULL ^ allowed)) == 0]
                for p in P.tolist():
                    h = P[((P | p) & m) == m]
                    if len(h): return ('OAI21', [p, int(h[0]), c])
        A = s.upto(t - D['NAND3'])
        if len(A):
            K = A[(A & m) == m]
            for a in K.tolist():
                Ka = np.unique(K & a)
                for ab in Ka.tolist():
                    h = K[(K & ab) == m]
                    if len(h):
                        b = int(K[(K & a) == ab][0]); return ('NAND3', [a, b, int(h[0])])
        A = s.upto(t - D['NAND4'])
        if len(A):
            K = A[(A & m) == m]
            if len(K):
                P2 = {}
                for a in K.tolist():
                    for ab, b in zip((K & a).tolist(), K.tolist()): P2.setdefault(ab, (a, b))
                keys = np.array(list(P2.keys()), dtype=np.int64)
                for x in keys.tolist():
                    h = keys[(keys & x) == m]
                    if len(h): return ('NAND4', list(P2[x]) + list(P2[int(h[0])]))
        A = s.upto(t - D['OAI22'])
        if len(A):
            O = {}
            for a in A.tolist():
                o = A | a; sel = (o & m) == m
                for ov, b in zip(o[sel].tolist(), A[sel].tolist()): O.setdefault(ov, (a, b))
            keys = np.array(list(O.keys()), dtype=np.int64)
            for x in keys.tolist():
                h = keys[(keys & x) == m]
                if len(h): return ('OAI22', list(O[x]) + list(O[int(h[0])]))
        raise RuntimeError('no decomposition for %08x at %d' % (f, t))
    def build(s, f, gates, sig):
        """append gates computing f (a 5-var truth table); return signal name"""
        if f in sig: return sig[f]
        t = s.time(f); assert t is not None, 'function %08x not in library' % f
        cell, ops = s.decomp(f, t)
        if cell == 'IN': name = 'v%d' % VARS.index(f)
        else:
            ins = [s.build(o, gates, sig) for o in ops]
            name = 'w%d' % len(gates); gates.append((name, cell, ins))
        sig[f] = name; return name
def simulate(gates, out, n, wiring):
    """wiring[k] = S-box input index feeding generator input v_k; returns truth table (list) and arrival time"""
    M = 1 << n; X = np.arange(M)
    val = {'v%d' % k: ((X >> wiring[k]) & 1).astype(bool) for k in range(5)}; arr = {'v%d' % k: 0 for k in range(5)}
    for name, cell, ins in gates:
        v = [val[i] for i in ins]
        if cell == 'INV': r = ~v[0]
        elif cell == 'NAND2': r = ~(v[0] & v[1])
        elif cell == 'NAND3': r = ~(v[0] & v[1] & v[2])
        elif cell == 'NAND4': r = ~(v[0] & v[1] & v[2] & v[3])
        elif cell == 'NOR2': r = ~(v[0] | v[1])
        elif cell == 'OAI21': r = ~((v[0] | v[1]) & v[2])
        elif cell == 'OAI22': r = ~((v[0] | v[1]) & (v[2] | v[3]))
        val[name] = r; arr[name] = max(arr[i] for i in ins) + D[cell]
    return val[out].astype(int), arr[out]
def props(S, n):
    M = 1 << n; Sa = np.array(S); X = np.arange(M)
    du = max(np.bincount(Sa ^ Sa[X ^ a], minlength=M).max() for a in range(1, M))
    pc = np.array([bin(i).count('1') & 1 for i in range(M)])
    H = 1 - 2 * pc[np.bitwise_and.outer(X, X)]
    lin = max(np.abs(H @ (1 - 2 * pc[Sa & u])).max() for u in range(1, M))
    def deg(f):
        a = f.copy()
        for k in range(n):
            for x in range(M):
                if (x >> k) & 1: a[x] ^= a[x ^ (1 << k)]
        return max((bin(x).count('1') for x in range(M) if a[x]), default=0)
    dmin = min(deg(pc[Sa & u].astype(np.uint8)) for u in range(1, M))
    return du, lin, M // 2 - lin // 2, dmin
def main():
    lib = Lib(sys.argv[1], int(round(float(sys.argv[2]) * 1000)))
    coords = []; n = None; rs = None
    for l in open(sys.argv[3]):
        t = l.split()
        if not t: continue
        if t[0] == 'N': n = int(t[1])
        kv = dict(x.split('=') for x in t if '=' in x and not x.startswith('t='))
        if t[0] == 'C': coords.append((int(kv['g'], 16), [int(c) for c in kv['vars']]))
        if t[0] == 'RS': rs = (int(kv['g'], 16), [int(c) for c in kv['vars']])
    if rs: coords = [(rs[0], [(v + i) % n for v in rs[1]]) for i in range(n)]   # bit i reads rotr(x,i): input v -> x[(v+i) mod n]
    M = 1 << n; S = np.zeros(M, dtype=int); lat = 0; cells = 0; out = []
    cache = {}
    for i, (g, vs) in enumerate(coords):
        tg, tc = lib.time(g), lib.time(FULL ^ g)       # free output complement: build the faster polarity
        if tg is None or (tc is not None and tc < tg): g = FULL ^ g
        coords[i] = (g, vs)
        if g not in cache:
            gates = []; sig = {}; o = lib.build(g, gates, sig); cache[g] = (gates, o)
        gates, o = cache[g]
        tt, a = simulate(gates, o, n, vs); S |= tt << i; lat = max(lat, a); cells += len(gates)
        want = np.array([(g >> sum(((x >> vs[k]) & 1) << k for k in range(5))) & 1 for x in range(M)])
        assert (tt == want).all(), 'netlist does not compute coordinate %d' % i
        out.append((i, g, vs, gates, o, a))
    assert sorted(S.tolist()) == list(range(M)), 'not a bijection'
    du, lin, nl, dmin = props(S.tolist(), n)
    print('OK n=%d latency=%.3f DU=%d L=%d NL=%d deg=%d cells=%d%s' % (n, lat / 1000, du, lin, nl, dmin, cells, ' rotation-symmetric' if rs else ''))
    print('S =', ' '.join(map(str, S.tolist())))
    if len(sys.argv) > 4:
        with open(sys.argv[4], 'w') as fh:
            fh.write('# n=%d latency=%.3f DU=%d L=%d NL=%d deg=%d\nS %s\n' % (n, lat / 1000, du, lin, nl, dmin, ' '.join(map(str, S.tolist()))))
            for i, g, vs, gates, o, a in out:
                fh.write('COORD %d g=%08x arrival=%.3f inputs: %s out=%s\n' % (i, g, a / 1000, ' '.join('v%d=x%d' % (k, vs[k]) for k in range(5)), o))
                for name, cell, ins in gates: fh.write('  %s = %s(%s)\n' % (name, cell, ','.join(ins)))
if __name__ == '__main__': main()
