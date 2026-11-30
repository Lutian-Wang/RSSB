#!/bin/bash
cd "$(dirname "$0")"
echo "=== processes ==="
pgrep -af 'affit2|run.sh' || echo none
echo "=== run.log ==="
tail -20 out/run.log 2>/dev/null
echo "=== walk/hits ==="
wc -l out/walk.log out/hits.log 2>/dev/null
tail -5 out/hits.log 2>/dev/null
tail -5 out/walk.log 2>/dev/null
