#!/usr/bin/env python3
"""Find involutory RSSBs among cands.txt and report walk.log fit status at 182.654."""
rl = lambda x, k: ((x << k) | (x >> (8 - k))) & 255 if k % 8 else x

def sbox_from_tt(tt):
    S = [0] * 256
    for x in range(256):
        for i in range(8):
            # output bit i = generator(rotr(x, i)): bit of tt at rotr(x,i)
            xi = rl(x, (8 - i) % 8)  # rotr by i = rotl by 8-i
            # verify_rs: input wire k <- bit (k+i) mod 8, i.e. generator on rotl(x,-i)? 
            # "output bit i = generator(rotr(x, i))"
            yi = int(tt[rl(x, (8 - i) % 8)]) if False else None
    # Match verify_rs: vals[k] = bit (k+i) of x, so generator sees rotl(x, -i) = rotr(x, i)
    for x in range(256):
        y = 0
        for i in range(8):
            # wires: bit k of input to gen = x bit (k+i) mod 8
            # equivalent: gen input word = rotr(x, i)
            xin = rl(x, (8 - i) % 8)  # rotr i
            y |= int(tt[xin]) << i
        S[x] = y
    return S

# Actually verify_rs says: input wire k <- bit (k+i) mod 8
# So the 8-bit word fed to generator has bit k = x_{(k+i) mod 8}
# That word equals rotr(x, i) if bit0 of word = x_i, bit1 = x_{i+1}, ...
# word bit k = x_{(k+i)%8} => word = bits of x starting at i = rotr(x,i) when bit0 is LSB.
# tt[xin] with xin = sum_k word_k * 2^k = sum_k x_{(k+i)%8} * 2^k = rotr(x,i)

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

invol = []
for line in open('cands.txt'):
    p = line.split()
    if len(p) < 6:
        continue
    id_, c1, c2, ic, oc, tt = int(p[0]), int(p[1]), int(p[2]), int(p[3]), int(p[4]), p[5]
    S = sbox_from_tt(tt)
    if all(S[S[x]] == x for x in range(256)):
        fp = sum(S[x] == x for x in range(256))
        invol.append((id_, c1, c2, ic, oc, fp))

print(f'involutions among candidates: {len(invol)}')
for row in invol:
    print(' ', row)

# walk status
walk = {}
for line in open('out/walk.log'):
    t = line.split()
    if len(t) >= 3:
        walk.setdefault(int(t[0]), []).append((t[1], t[2]))

print('\nwalk results for involutions:')
for id_, *_ in invol:
    rows = walk.get(id_, [])
    print(f'  id {id_}: {rows if rows else "NO ENTRY"}')

print('\nhits.log involution=True count:')
n = 0
for line in open('out/hits.log'):
    if 'involution=True' in line:
        n += 1
        print(' ', line.strip()[:120])
print(' total', n)

# any netlists claiming involution
import os, glob
print('\nres files for involution ids:')
for id_, *_ in invol:
    files = sorted(glob.glob(f'out/id{id_}_*.res') + glob.glob(f'hits/id{id_}_*.res'))
    print(f'  id {id_}: {files or "none"}')
