#!/usr/bin/env python3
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

def tt0(S):
    return ''.join(str(S[x] & 1) for x in range(256))

def canon(tt):
    rl = lambda x, k: ((x << k) | (x >> (8 - k))) & 255
    g = [int(c) for c in tt]
    return min(''.join(str(g[rl(x, k)]) for x in range(256)) for k in range(8))

cands = {}
tt_to_id = {}
meta = {}
for line in open('cands.txt'):
    p = line.split()
    if len(p) < 6: continue
    i = int(p[0]); tt = p[5]
    cands[i] = tt
    meta[i] = tuple(map(int, p[1:5]))
    tt_to_id[canon(tt)] = i

best = {}
for line in open('out/walk.log'):
    t = line.split()
    if len(t) < 3 or not t[2].startswith('hd='): continue
    i, T, h = int(t[0]), t[1], int(t[2].split('=')[1])
    best.setdefault(i, {})
    best[i][T] = min(h, best[i].get(T, 99))

ok182 = sorted(i for i, d in best.items() if d.get('182.654') == 0)
print('hd=0 at 182.654:', len(ok182))

rows = []
for i in ok182:
    S = sbox_from_tt(cands[i])
    inv = [0]*256
    for x in range(256):
        inv[S[x]] = x
    j = tt_to_id.get(canon(tt0(inv)))
    hj = best.get(j, {}).get('182.654') if j is not None else None
    invol = all(S[S[x]] == x for x in range(256))
    rows.append((i, j, hj, invol, best.get(i,{}).get('180.538')))

both = [(i,j,hj,invol) for i,j,hj,invol,_ in rows if j is not None and hj == 0]
# undirected unique
seen=set(); pairs=[]
for i,j,hj,invol in both:
    key=tuple(sorted((i,j)))
    if key in seen: continue
    seen.add(key); pairs.append((i,j,invol))
print('undirected pairs both ok at 182.654:', len(pairs))
for i,j,invol in pairs:
    print(f'  {i} <-> {j}  involution_S={invol}')

print('\n180.538 S and inverse 182 status:')
for i in sorted(i for i,d in best.items() if d.get('180.538')==0):
    S=sbox_from_tt(cands[i]); inv=[0]*256
    for x in range(256): inv[S[x]]=x
    j=tt_to_id.get(canon(tt0(inv)))
    print(f'  S={i} inv={j} inv@182={best.get(j,{}).get("182.654")} inv@180={best.get(j,{}).get("180.538")}')
