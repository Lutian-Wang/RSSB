#!/bin/bash
cd "$(dirname "$0")"
echo "walk_lines=$(wc -l < out/walk.log)"
echo "unique_ids=$(awk '{print $1}' out/walk.log | sort -u | wc -l)"
echo "hd=0 by T:"
awk '$3=="hd=0"{c[$2]++} END{for (t in c) print " ", t, c[t]}' out/walk.log | sort
echo "attempts at 180.538:"
awk '$2=="180.538"{n++; if($3=="hd=0") h++} END{print "  total",n+0," hd0",h+0}' out/walk.log
echo "best hd at 180.538:"
awk '$2=="180.538"{print}' out/walk.log | sort -t= -k2 -n | head -10
echo "hits.log lines=$(wc -l < out/hits.log)"
grep 180.538 out/hits.log || echo "  no verified hit below 182.654 yet"
