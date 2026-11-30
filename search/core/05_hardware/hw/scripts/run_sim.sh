#!/bin/bash
# Functional check of every netlist against its S-box table (all inputs).
# usage: CELLS=/path/NangateOpenCellLibrary.v bash run_sim.sh [verilog dir]
D=${1:-../verilog}
for v in $D/sbox*.v $D/bilgin*.v; do
  top=$(basename $v .v); iverilog -o /tmp/tb_$top $D/tb_$top.v $v $CELLS && vvp -n /tmp/tb_$top | grep -E "PASS|FAIL"
done
