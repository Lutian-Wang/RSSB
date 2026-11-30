import re
import struct
import sys
from pathlib import Path


def check_witness(library_path, log_path, bound):
    log = Path(log_path).read_text(encoding="utf-8")
    logged_tables = re.findall(r"^\s*coordinates \([^\n]+\): ([0-9a-f ]+)$", log, re.M)
    assert len(logged_tables) == 1
    tables = [int(value, 16) for value in logged_tables[0].split()]
    logged_sbox = re.findall(r"\bS = ([0-9 ]+)$", log, re.M)
    assert len(logged_sbox) == 1
    logged_sbox = list(map(int, logged_sbox[0].split()))
    assert len(tables) == 5

    def make_sbox(truth_tables):
        return [sum(((truth >> value) & 1) << bit for bit, truth in enumerate(truth_tables))
                for value in range(32)]

    assert make_sbox(tables) == logged_sbox
    complement = 0xFFFFFFFF
    targets = set(tables) | {truth ^ complement for truth in tables}
    found = {}
    with Path(library_path).open("rb") as library:
        keep_reading = True
        while keep_reading:
            block = library.read(8 * 16384)
            if not block:
                break
            for truth, cost in struct.iter_unpack("<II", block):
                if cost > bound:
                    keep_reading = False
                    break
                if truth in targets and truth not in found:
                    found[truth] = cost

    chosen = [min((truth, truth ^ complement), key=lambda value: found.get(value, float("inf")))
              for truth in tables]
    costs = [found[truth] for truth in chosen]
    sbox = make_sbox(chosen)
    assert sorted(sbox) == list(range(32))
    du = 0
    for difference in range(1, 32):
        row = [0] * 32
        for value in range(32):
            row[sbox[value] ^ sbox[value ^ difference]] += 1
        du = max(du, max(row))
    linearity, min_degree = 0, 5
    for mask in range(1, 32):
        truth = [(output & mask).bit_count() & 1 for output in sbox]
        linearity = max(linearity, max(abs(sum(
            (-1) ** (truth[value] ^ ((value & input_mask).bit_count() & 1))
            for value in range(32))) for input_mask in range(32)))
        for bit in range(5):
            for index in range(32):
                if index & (1 << bit):
                    truth[index] ^= truth[index ^ (1 << bit)]
        min_degree = min(min_degree, max(index.bit_count() for index, term in enumerate(truth) if term))
    assert (max(costs), du, linearity, min_degree) == (bound, 4, 16, 3)
    print(f"Verified logged (4,16) witness at {bound / 1000:.3f} ps using l115.bin")
    print(f"DU={du} L={linearity} min_component_degree={min_degree}")
    print("Coordinate truth tables (chosen realizable polarities):", *(f"{truth:08x}" for truth in chosen))
    print("Coordinate latencies (ps):", *(f"{cost / 1000:.3f}" for cost in costs))
    print("S =", *sbox)


if __name__ == "__main__":
    check_witness(sys.argv[1], sys.argv[2], 89466)
