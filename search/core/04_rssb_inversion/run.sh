#!/bin/bash
# Rotation-symmetric S-boxes affine equivalent to the AES S-box: walk every candidate generator down the latency ladder.
# usage: bash run.sh [jobs] [restarts]     (default: all cores, 20 restarts of 4M iterations per level)
# Found so far: 182.654 ps (hits/id1001_182.654.res); 30 of the 60 best-ranked candidates fit at 186.376 ps.
cd "$(dirname "$0")"; J=${1:-$(nproc)}; R=${2:-20}; mkdir -p bin out
g++ -O3 -march=native -std=c++17 -o bin/affit2 src/affit2.cpp 2>/dev/null
python3 verify_rs.py data/lib_LN_c0.bin hits/id1001_182.654.res | cut -c1-150      # self-check
walk(){ id=$1; R=$2; t=$(awk -v i=$id '$1==i{print $6}' cands.txt); best=none
  for T in 182.654 180.538 175.773 170.326; do
    r=$(TT=$t bin/affit2 data/lib_LN_c0.bin $T data/shape_7level.txt 4000000 $((id*131+17)) $R out/id${id}_$T.res 2>/dev/null | grep -o "hd=[0-9]*")
    echo "$id $T $r" >> out/walk.log
    if [ "$r" = "hd=0" ]; then best=$T; python3 verify_rs.py data/lib_LN_c0.bin out/id${id}_$T.res out/id${id}_$T.net.txt | head -1 | sed "s/^/id $id: /" >> out/hits.log; else break; fi
  done; }
export -f walk
# best-ranked candidates first (ranking = Hamming distance reached in a short screening run at 180.538 ps)
sort -t= -k2 -n hits/screen_180.538_600k.log | awk '{print $1}' | xargs -P $J -I{} bash -c "walk {} $R"
echo "done; hits in out/hits.log"; sort -t= -k2 -n out/hits.log 2>/dev/null | head
