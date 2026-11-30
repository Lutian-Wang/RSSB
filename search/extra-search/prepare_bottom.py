"""Derive a complete (both polarities, all weights) operand-library generator."""
from pathlib import Path
base=Path(__file__).resolve().parent
src=(base.parent/"core/02_exact_search/src/lib5.cpp").read_text()
fragment="const bool top = t > TMAX-D_N2;"
assert src.count(fragment)==1
(base/"bottom5.cpp").write_text(src.replace(fragment,"const bool top = false;"),encoding="ascii")
