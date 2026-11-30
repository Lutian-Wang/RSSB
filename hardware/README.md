# `hardware/`

| Path | Paper Correspondence |
| --- | --- |
| `runs.tsv` | Table 8: Metadata, target constraints, arrival times, and areas for all 25 synthesized modules |
| `designs/<name>/source.v` | Pre-synthesis structural Verilog input (circuit or LUT) |
| `designs/<name>/sized.v` | Post-synthesis gate-sized Verilog netlist |
| `designs/<name>/truth.hex` | Reference truth table for `<name>` |
| `designs/<name>/passing/` | Design Compiler `timing.rpt`, `area.rpt`, and `run.log` at the tightest passing constraint |
| `designs/<name>/tighter/` | Design Compiler reports `2 ps` tighter (timing violated) |
| `Nangate45/` | NanGate 45-nm Open Cell Library (`typical.db`, `.lib`, `NangateOpenCellLibrary.v`, license) |
| `fixed-netlist/push_one.tcl`, `setup.tcl` | Design Compiler sizing script (`INV_X1` input driver, $4\times\textsf{INV\_X1}$ output load, zero wire load) |
| `fixed-netlist/gen_rom.py`, `rebuild_lut.py` | Standard-cell LUT generator and verifier for Table 8 |
| `replay.py` | Script to rerun Design Compiler for any row of Table 8 |
