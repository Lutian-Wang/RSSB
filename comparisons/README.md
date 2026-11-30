# `comparisons/`

| Path | Paper Correspondence |
| --- | --- |
| `pairs.csv` | Table 7: 13 reference-vs.-ours circuit pairs and model latencies (in fs) |
| `verify.py` | Standalone verifier for `pairs.csv` and `witnesses/*.json` |
| `witnesses/*-net.json`, `*-map.json` | Section 4.2 & Table 7: Gate-level netlists and truth tables for `[Ras22]`, `[Bilgin20]`, `[JCF26]`, 7-bit normal-basis $x^3$ (`gold7-*`), and paired designs |
| `table6/*.json`, `JCL25-12GE.txt` | Table 6: Reconstructed `[Ras22]` and `[JCL25]` 3- to 5-bit reference netlists |
| `search/ras-results.zip` | Released truth tables from `[Ras22]` |
| `search/*.py` | Reference mapping scripts (`ras-map.py`, `bilgin-circuits.py`, `gold7.py`, `small-ours.py`) |
| `references.bib` | BibTeX entries for compared works |
