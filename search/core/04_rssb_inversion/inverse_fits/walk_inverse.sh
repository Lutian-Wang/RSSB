#!/bin/bash
# Circuit of S^{-1} for one 8-bit RSSB, same method as Sec. 4.3 (top structure, ladder, 20-40 restarts of 4e6 iterations).
# usage: bash walk_inverse.sh <sbox table file> <name> [start latency, default 175.773]
# needs (from aes_rs_pkg): bin/affit2, data/lib_LN_c0.bin, data/shape_7level.txt, verify_rs.py, verify.py
# The ladder goes upward until a fit is found; then one level downward is tried.
# For the 3-level OAI21 S-boxes (150-158 ps) also try their own top structure as shape file (SHAPE=...).
PKG=${PKG:-../aes_rs_pkg}; SHAPE=${SHAPE:-$PKG/data/shape_7level.txt}
TT=$(python3 make_inv_tt.py "$1"); name=$2; start=${3:-175.773}
LADDER="150.003 152.652 158.490 175.773 180.538 182.654 186.376 188.492 191.141 193.257"
for T in $LADDER; do
  awk -v a=$T -v b=$start 'BEGIN{exit !(a>=b)}' || continue
  r=$(TT=$TT $PKG/bin/affit2 $PKG/data/lib_LN_c0.bin $T $SHAPE 4000000 7 40 inv_${name}_$T.res 2>/dev/null | grep -o "best hd=[0-9]*" | tail -1)
  echo "$name $T $r" | tee -a walk_inverse.log
  if [ "$r" = "best hd=0" ]; then
    python3 $PKG/verify_rs.py $PKG/data/lib_LN_c0.bin inv_${name}_$T.res inv_${name}_$T.net.txt | head -1
    break
  fi
done
