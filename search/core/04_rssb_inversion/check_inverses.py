#!/usr/bin/env python3
"""For each hd=0 at T, find inverse generator id among cands and its walk status."""
rl = lambda x, k: ((x << k) | (x >> (8 - k))) & 255 if k % 8 else x

def sbox_from_tt(tt):
    S = [0] * 256
    for x in range(256):
        y = 0
        for i in range(8):
            xin = 0
            for k in range(8):
                if (x >> ((k + i) % 8)) & 1:
                    xin |= 1 << k
            y |= int(tt[xin]) << i
        S[x] = y
    return S

def tt0_from_S(S):
    # generator = coordinate 0 of S
    return ''.join(str((S[x] >> 0) & 1) for x in range(256))

def canon_tt(tt):
    g = [int(c) for c in tt]
    return min(''.join(str(g[rl(x, k)]) for x in range(256)) for k in range(8))

cands = {}
tt_to_id = {}
for line in open('cands.txt'):
    p = line.split()
    if len(p) < 6: continue
    i, tt = int(p[0]), p[5]
    cands[i] = tt
    tt_to_id[canon_tt(tt)] = i

# walk best per id
best = {}
for line in open('out/walk.log'):
    t = line.split()
    if len(t) < 3: continue
    i, T, hd = int(t[0]), t[1], t[2]
    if hd.startswith('hd='):
        h = int(hd.split('=')[1])
        if i not in best or (T, h) < (best[i][0] if False else ('999', 99)):
            pass
        cur = best.get(i, {})
        cur[T] = min(h, cur.get(T, 99))
        best[i] = cur

# all ids with hd=0 at some T
ok = []
for i, d in best.items():
    for T, h in d.items():
        if h == 0:
            ok.append((i, T))

pairs_182 = []
pairs_180 = []
for i, T in ok:
    if i not in cands: continue
    S = sbox_from_tt(cands[i])
    Sin = [0]*256
    for x in range(256):
        Sin[S[x]] = x
    inv_tt = tt0_from_S(Sin)
    j = tt_to_id.get(canon_tt(inv_tt))
    bi = best.get(i, {})
    bj = best.get(j, {}) if j is not None else {}
    rec = (i, j, T, bi, bj)
    if T == '180.538':
        pairs_180.append(rec)
    if T == '182.654' and bi.get('182.654') == 0:
        pairs_182.append((i, j, bi.get('182.654'), bj.get('182.654') if j is not None else None, bj))

# unique S at 182 with both directions hd=0
both = []
seen = set()
for i, j, hi, hj, bj in pairs_182:
    if j is None or hj != 0: continue
    key = tuple(sorted((i, j)))
    if key in seen: continue
    seen.add(key)
    both.append((i, j))

print('180.538 successes:', sorted({i for i,T in ok if T=='180.538'}))
print('their inverses at 182.654:')
for i, T in ok:
    if T != '180.538': continue
    S = sbox_from_tt(cands[i])
    Sin = [0]*256
    for x in range(256): Sin[S[x]] = x
    j = tt_to_id.get(canon_tt(tt0_from_S(Sin)))
    print(f'  S id={i} -> S^-1 id={j} walk={best.get(j)}')

print(f'\npairs both hd=0 at 182.654: {len(both)}')
for a,b in both:
    print(f'  ({a}, {b})')

print('\ninvolution ids among 182 hd=0:', [i for i,T in ok if T=='182.654' and i in {0,33,330,363,660,693}])
