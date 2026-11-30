# Supporting Material: Latency-Oriented Construction of Rotation-Symmetric S-boxes

## Directory Layout

| Path | Paper Correspondence |
| --- | --- |
| `verify_artifact.py` | End-to-end verification script for Tables 1--8, Figure 3, netlists, and synthesis reports |
| `tables/` | TSV tables, truth tables (`.hex`), and model witnesses for Tables 1--8 |
| `search/` | Primitive libraries ($\mathcal{R}_4$, $\mathcal{R}_5$), search/enumeration source code, logs, and Verilog netlists (Sections 3--4) |
| `comparisons/` | Reference circuit reconstructions (`[Ras22]`, `[Bilgin20]`, `[JCF26]`, `[JCL25]`) and 7-bit $x^3$ netlist (Section 4.2, Tables 6--7) |
| `hardware/` | Synopsys Design Compiler scripts, NanGate 45-nm library, LUT generator, and 25 synthesized designs (Section 4.3, Table 8) |
| `checks/` | Standalone C++/Python enumerators and M1--M5 delay evaluator (Sections 3.1, 4.1, 4.3) |
| `figures/` | Plot data and TikZ source for Figure 3 |

## Paper-to-File Index

| Paper Item | Files |
| --- | --- |
| Table 1 (Sec. 1.2) | `tables/table1.tsv` |
| Table 2 (Sec. 2.2) | `tables/table2.tsv` |
| Table 3 (Sec. 3.2) | `tables/table3.tsv` |
| Sec. 4.1 (4-input bounds) | `tables/four-input-enumeration.tsv`, `checks/enumerate_four_inputs.cpp` |
| Table 4 (Sec. 4.1) | `tables/table4.tsv`, `search/rotation-period/` |
| Table 5 (Sec. 4.1 & 4.2) | `tables/table5.tsv`, `search/core/03_joint_search/`, `search/core/04_rssb_inversion/`, `search/extra-search/`, `search/inverse-circuits/` |
| Figure 3 (Sec. 4.1) | `figures/figure3.tsv`, `figures/figure3.tex` |
| Sec. 4.2 (7-bit $x^3$) | `comparisons/witnesses/gold7-net.json`, `comparisons/search/gold7.py` |
| Table 6 (Sec. 4.3) | `tables/table6.tsv`, `tables/table6-references.tsv`, `comparisons/table6/`, `search/manuscript-verification/` |
| Table 7 (Sec. 4.3) | `tables/table7.tsv`, `comparisons/pairs.csv`, `comparisons/witnesses/` |
| Table 8 (Sec. 4.3) | `tables/table8.tsv`, `hardware/runs.tsv`, `hardware/designs/` |

## Verification

```shell
python -B verify_artifact.py
python -B verify_artifact.py --hdl
```
