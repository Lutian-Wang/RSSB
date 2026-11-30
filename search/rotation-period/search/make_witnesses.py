"""Reconstruct the selected coordinate circuits from the original exact library."""
import argparse
import importlib.util
import json
from pathlib import Path

import numpy as np


def select_runs(folder):
    rows = []
    for path in [folder / "r1-seeds.txt", *sorted(folder.glob("r*-*.hits"))]:
        for line in path.read_text().splitlines():
            record = tuple(map(int, line.split()))
            assert len(record) == 5 + 3 * record[0]
            rows.append((record, path.name))

    selected = {}
    for r in (1, 2, 4, 8):
        group = [(v, path) for v, path in rows if v[0] == r]
        def pick(name, candidates, order):
            row = min(candidates, key=lambda pair: (*order(pair[0]), pair[0][5:], pair[1]))
            if row[0] not in [x[0] for x in selected.values()]:
                selected[name] = row
        pick(f"r{r}_du", group, lambda v: (v[1], v[2], -v[3], v[4]))
        best_du = min(v[1] for v, _ in group)
        pick(f"r{r}_fast", (pair for pair in group if pair[0][1] == best_du),
             lambda v: (v[4], v[2], -v[3]))
        if r >= 2:
            pick(f"r{r}_linear", group, lambda v: (v[2], v[1], -v[3], v[4]))
    return selected


def unpack(record):
    for mask, word, time in zip(record[5::3], record[6::3], record[7::3]):
        pins = [i for i in range(8) if mask & (1 << i)]
        if len(pins) == 4:
            pins.append(next(i for i in range(8) if i not in pins))
            word |= word << 16
        assert len(pins) == 5
        yield word, pins, time


def load_library(module, path, selected):
    data = np.memmap(path, dtype="<u4", mode="r").reshape(-1, 2)
    times = sorted({t for record, _ in selected.values() for _, _, t in unpack(record)})
    target_words = {}
    cuts = sorted(set([87315, *times, *(t+1 for t in times)]))
    bounds = dict(zip(cuts, map(int, np.searchsorted(data[:, 1], cuts))))
    for record, _ in selected.values():
        for word, _, t in unpack(record):
            words = data[bounds[t]:bounds[t+1], 0]
            for candidate in (word, word ^ 0xffffffff):
                i = np.searchsorted(words, candidate)
                if i < len(words) and int(words[i]) == candidate:
                    target_words[word, t] = candidate
                    break
            else:
                raise ValueError(f"Missing generator {word:08x} at {t} fs")
    base = data[:bounds[87315]].astype(np.int64)
    extra = np.array([(w,t) for (_,t), w in target_words.items() if t > 87314], dtype=np.int64)
    available = np.unique(np.vstack((base, extra.reshape(-1,2))), axis=0)
    lib = module.Lib.__new__(module.Lib)
    lib.f, lib.t = available.T
    lib.of, lib.ot = base.T
    return lib, target_words


PINS = {
    "INV": ("A",), "NOR2": ("A1","A2"), "NAND2": ("A1","A2"),
    "NAND3": ("A1","A2","A3"), "NAND4": ("A1","A2","A3","A4"),
    "OAI21": ("B1","B2","A"), "OAI22": ("A1","A2","B1","B2"),
}


def write_witness(out, name, record, source, lib, available):
    r, du, lin, degree, fs = record[:5]
    raw = list(unpack(record))
    gens = [(available[w,t], pins, t) for w, pins, t in raw]
    coords = []
    for i in range(8):
        word, pins, t = gens[i % r]
        rotated = [(p + i - i % r) % 8 for p in pins]
        coords.append((word, rotated, t))
    expected = []
    for x in range(256):
        y = 0
        for j, (word,pins,_) in enumerate(coords):
            local = sum(((x >> pin) & 1) << i for i,pin in enumerate(pins))
            y |= ((word >> local) & 1) << j
        expected.append(y)
    (out / f"{name}.hex").write_text("".join(f"{y:02x}\n" for y in expected), encoding="ascii")
    net = [f"module {name}(input [7:0] x, output [7:0] y);"]
    for j,(word,pins,t) in enumerate(coords):
        gates = []
        output = lib.build(word, gates, {})
        wires = {f"v{k}": f"x[{p}]" for k,p in enumerate(pins)}
        for local,cell,ins in gates:
            wire = f"b{j}_{local}"
            pins_v = [f".{p}({wires[a]})" for p,a in zip(PINS[cell], ins)]
            pins_v.append(f".ZN({wire})")
            net.extend([f"  wire {wire};", f"  {cell}_X1 u_{wire} ({', '.join(pins_v)});"])
            wires[local] = wire
        net.append(f"  assign y[{j}] = {wires[output]};")
    net.append("endmodule")
    (out / f"{name}.v").write_text("\n".join(net)+"\n", encoding="ascii")
    return dict(name=name, run=source, r=r, du=du, linearity=lin, dmin=degree, delay_fs=fs,
                generators=[dict(word=f"{g:08x}", pins=pins, delay_fs=t) for g,pins,t in gens])


def main():
    p = argparse.ArgumentParser()
    p.add_argument("runs", type=Path)
    p.add_argument("library", type=Path)
    p.add_argument("recon", type=Path)
    p.add_argument("out", type=Path)
    args = p.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    spec = importlib.util.spec_from_file_location("recon", args.recon)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    selected = select_runs(args.runs)
    lib, available = load_library(module, args.library, selected)
    results = []
    for name,(record,source) in selected.items():
        results.append(write_witness(args.out, name, record, source, lib, available))
        print(name, *record[:5], flush=True)
    (args.out / "index.json").write_text(json.dumps(results, indent=2)+"\n", encoding="utf-8")


if __name__ == "__main__":
    main()
