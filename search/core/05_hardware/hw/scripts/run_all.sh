#!/bin/bash
set -u
cd "$(dirname "$0")"
CELLS=${CELLS:-../lib/nangate_func.v}
LIB=${LIB:-../../../../../hardware/Nangate45/liberty/NangateOpenCellLibrary_typical.lib}
echo "===== SIM ====="
CELLS="$CELLS" bash run_sim.sh
echo "===== STA INV_X1 ====="
LIB="$LIB" bash run_sta.sh
echo "HW_PACKAGE_DONE"
