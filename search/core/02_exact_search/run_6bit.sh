#!/bin/bash
# 6-bit (DU<=4, L<=16) with coordinates on at most 5 inputs: found 111.514 ps; levels <= 105.024 are exhausted.
# This exhausts 105.952 .. 111.022 (and stops at the first hit), which proves or improves 111.514 within this family.
cd "$(dirname "$0")"
bin/sboxN out/l115.bin 6 4 16 105.9 111.6 > out/n6_4_16.log 2>&1
