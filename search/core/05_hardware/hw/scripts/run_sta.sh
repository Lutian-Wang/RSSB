#!/bin/bash
# usage: LIB=/path/NangateOpenCellLibrary_typical.lib bash run_sta.sh [verilog dir] [drive cell]
# Writes one report per module and a table sta_summary.tsv (worst arrival time in ns, as printed by OpenSTA).
D=${1:-../verilog}; export DRIVE=${2:-INV_X1}; mkdir -p reports
echo -e "module\tdrive\tdata_arrival" > sta_summary.tsv
for v in $D/sbox*.v $D/bilgin*.v; do
  top=$(basename $v .v); V=$v TOP=$top sta -exit sta_one.tcl > reports/$top.$DRIVE.rpt 2>&1
  arr=$(grep -m1 "data arrival time" reports/$top.$DRIVE.rpt | awk '{print $1}')
  echo -e "$top\t$DRIVE\t$arr" >> sta_summary.tsv
done
cat sta_summary.tsv
