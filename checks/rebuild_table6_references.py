"""Rebuild the eight Table 6 reference circuits from the cited source rows and masks."""
import argparse
import csv
from functools import lru_cache
from decimal import Decimal
from pathlib import Path
import sys
from zipfile import ZipFile

import numpy as np

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "search/core/02_exact_search"))
sys.path.insert(0, str(ROOT / "comparisons/search"))
import recon5
from auditlib import Net


def word(mapping, bit):
    return sum(((value >> bit) & 1) << i for i, value in enumerate(mapping))


class LowerLibrary:
    def __init__(self, path):
        self.records = np.memmap(path, mode="r", dtype="<u4").reshape(-1, 2)

    @lru_cache(None)
    def upto(self, time):
        end = np.searchsorted(self.records[:, 1], time, side="right")
        return self.records[:end, 0]

    @lru_cache(None)
    def arrival(self, function):
        matches = np.flatnonzero(self.records[:, 0] == function)
        if len(matches) != 1:
            raise ValueError(f"Expected one record for operand {function:08x}")
        return int(self.records[matches[0], 1])


def read_cases():
    with (ROOT / "tables/table6-references.tsv").open(encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    cases = []
    with ZipFile(ROOT / "comparisons/search/ras-results.zip") as archive:
        for row in rows:
            if row["reference"] == "JCL25":
                text = (ROOT / "comparisons/table6" / row["collection_member"]).read_text()
                base = 10
            else:
                text = archive.read(row["collection_member"]).decode()
                base = 16
            raw = [int(v, base) for v in text.splitlines()[int(row["line"]) - 1].strip().strip(",").split(",")]
            phase, polarity = int(row["input_xor"]), int(row["output_xor"])
            mapping = [raw[x ^ phase] ^ polarity for x in range(len(raw))]
            cases.append((row, mapping, [word(mapping, j) for j in range(int(row["n"]))]))
    return cases


def root_times(cases):
    needed = sorted({value for row, _, coords in cases if row["n"] == "5" for value in coords})
    records = np.memmap(ROOT / "search/core/02_exact_search/out/l115.bin", mode="r", dtype="<u4").reshape(-1, 2)
    target = np.asarray(needed, dtype=np.uint32)
    times = {}
    for start in range(0, len(records), 100000):
        block = records[start:start + 100000]
        positions = np.minimum(np.searchsorted(target, block[:, 0]), len(target) - 1)
        for key, time in block[target[positions] == block[:, 0]]:
            times[int(key)] = int(time)
    if set(times) != set(needed):
        raise ValueError("Five-input library is missing a selected coordinate")
    return times


def rebuild(row, mapping, coordinates, times, lower):
    n = int(row["n"])
    net = Net(n)
    if n <= 4:
        repeat = 65535 // ((1 << (1 << n)) - 1)
        outputs = [net.lut(value * repeat, list(range(n)) + [0] * (4 - n)) for value in coordinates]
    else:
        @lru_cache(None)
        def emit(value):
            if value in recon5.VARS:
                return recon5.VARS.index(value)
            time = times[value] if value in times else lower.arrival(value)
            op, inputs = recon5.Lib.decomp(lower, value, time)
            return net.gate(op, *(emit(int(v)) for v in inputs))
        outputs = [emit(value) for value in coordinates]
    arrival = max(net.t[v] for v in outputs)
    assert net.evaluate(outputs) == mapping
    assert arrival == Decimal(row["model_ps"]) * 1000
    return net, outputs


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="a new directory for the eight JSON circuits")
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=False)
    cases = read_cases()
    times = root_times(cases)
    lower = LowerLibrary(ROOT / "search/extra-search/bottom99.bin")
    for row, mapping, coordinates in cases:
        net, outputs = rebuild(row, mapping, coordinates, times, lower)
        net.save(args.output / Path(row["netlist"]).name, outputs)
        print(f'{row["design"]}: {row["model_ps"]} ps', flush=True)
