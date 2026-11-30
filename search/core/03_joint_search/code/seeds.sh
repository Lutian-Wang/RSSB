#!/bin/bash
# usage: seeds.sh T shapefile firstseed nseeds iters tag [extra env assignments...]
T=$1; SHP=$(cat $2); S0=$3; N=$4; IT=$5; TAG=$6; shift 6
cd "$(dirname "$0")" || exit 1
mkdir -p runs
run(){ s=$1; env PREFIT=${PREFIT:-0.03} PH=${PH:-0.6} L0=300 L1=${L1:-20000} T0=3000 T1=1 CPS=5 SHAPE="$SHP" ./coevo_r lib_LN_c0.bin $T 2,3,4,5,6,7,8 $IT $s runs/${TAG}_s$s.res ${USEINV:-0} 2>/dev/null | tail -1 | sed "s/^/T=$T seed=$s /"; }
export -f run; export SHP T IT TAG
seq $S0 $((S0+N-1)) | xargs -P 2 -I{} bash -c 'run {}'
