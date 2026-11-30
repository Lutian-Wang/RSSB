#!/bin/bash
# 5-bit classes whose exact minimum is not yet proved.  Each program uses all cores; logs in out/.
# "EXHAUSTIVE" on a level line = proved that no S-box of the class exists at that latency.
cd "$(dirname "$0")"
# (DU<=4, L<=16): proved >= 87.350, found 93.188.  Exhaust 87.350 .. 91.582 (5 levels).
bin/sbox5 out/l115.bin 4 16 87.3 93.2 > out/c5_4_16.log 2>&1
# (DU<=2, L<=12), i.e. all 5-bit APN permutations: proved >= 97.953, found 110.471 (L=8).  Heavy above ~101 ps.
bin/sbox5 out/l115.bin 2 12 97.9 110.4 > out/c5_2_12.log 2>&1
# (DU<=4, L<=12): found <= 110.471
bin/sbox5 out/l115.bin 4 12 0 110.4 > out/c5_4_12.log 2>&1
