#!/usr/bin/env python3
"""Generator truth table of S^{-1} for an 8-bit rotation-symmetric S-box.
usage: make_inv_tt.py "S(0) S(1) ... S(255)"   (or a file with the 256 values)
prints the 256-char 0/1 string of coordinate 0 of S^{-1} (bit x = S^{-1}(x)_0), the TT input of affit2."""
import sys, os
arg = sys.argv[1]
vals = [int(t) for t in (open(arg).read() if os.path.exists(arg) else arg).split()]
assert sorted(vals) == list(range(256)), 'not a permutation'
rl = lambda x: ((x << 1) | (x >> 7)) & 255
assert all(vals[rl(x)] == rl(vals[x]) for x in range(256)), 'not rotation symmetric'
inv = [0] * 256
for x, y in enumerate(vals): inv[y] = x
print(''.join(str(inv[x] & 1) for x in range(256)))
