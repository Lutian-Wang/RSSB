# `search/`

| Path | Paper Correspondence |
| --- | --- |
| `core/03_joint_search/code/lib4.cpp`, `lib_LN_c0.bin` | Section 3.1: 4-input primitive set $\mathcal{R}_4$ builder and binary table ($2^{16}$ entries) |
| `core/02_exact_search/src/lib5.cpp` | Section 3.1: 5-input primitive set $\mathcal{R}_5$ builder (`g++ -O3 -fopenmp lib5.cpp -o lib5 && ./lib5 115.2 out/l115.bin`) |
| `extra-search/bottom5.cpp` | Section 3.1: Auxiliary 5-input lower-level table builder for netlist reconstruction |
| `core/02_exact_search/` | Sections 3.1 & 4.1: Exact 5-bit S-box enumeration (Algorithm 1), 6- and 7-bit 5-input RSSB enumeration, and `recon5.py` netlist builder |
| `core/06_replay/` | Sections 4.1 & 4.3: Single-thread exact enumeration logs and reconstructed `89.466 ps` ($n=5$) and `105.952 ps` ($n=6$) circuits |
| `manuscript-verification/` | Section 4.3 (Table 6): 5-bit APN `(2,8)` direct enumeration (`sbox5.cpp`) and $x^{15}$ Walsh-multiset check (`check_apn_spectrum.py`) |
| `rotation-period/` | Section 4.1 (Table 4): 8-bit 5-input exhaustive ($r=1,2$) and heuristic ($r=4,8$) searches and witnesses (`witnesses/r*.v`) |
| `core/03_joint_search/` | Sections 3.3 & 4.1 (Table 5): Algorithm 2 joint stochastic search, upper-level templates, and $r=1$ 8-bit RSSB results |
| `inverse-circuits/` | Section 4.1 (Table 5): 54-leaf inverse circuits (`180.538 ps`) for the three non-involutive $r=1$ joint-search RSSBs |
| `core/04_rssb_inversion/` | Section 4.2 (Table 5): 8-bit field-inversion affine class (`1,024` representatives, forward `180.538 ps` and inverse `182.654 ps` fits) |
| `extra-search/` | Sections 4.1 & 4.2 (Table 5): $r=2$ `(8,64,7)` (`152.652 ps`) and involutive `(4,32,7)` (`180.538 ps`) searches and netlists (`witnesses/`) |
| `core/05_hardware/hw/` | Section 4.3: Structural Verilog emitters and testbenches |
