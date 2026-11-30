"""Regenerate Table 8 structural LUTs from the deposited truth tables."""
import argparse
import csv
from pathlib import Path
import re
import sys

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / "fixed-netlist"))
import gen_rom


def six_bit_network(name, table):
    net = gen_rom.Net(name, 6)
    inverted = [gen_rom.inv(net, f"x[{bit}]") for bit in range(6)]

    def literal(bit, polarity):
        return f"x[{bit}]" if polarity else inverted[bit]

    low = gen_rom.predecode(net, literal, 0, 3)
    high = gen_rom.predecode(net, literal, 3, 3)
    words = []
    for address in range(64):
        word = net.w()
        net.g("NOR2_X1", ("ZN", word), A1=low[address & 7], A2=high[address >> 3])
        words.append(word)
    for bit in range(6):
        active = [word for address, word in enumerate(words) if table[address] >> bit & 1]
        node, polarity = gen_rom.or_tree(net, active)
        gen_rom.drive_y(net, bit, node, polarity)
    return net


def tokens(text):
    return re.findall(r"[a-zA-Z_][a-zA-Z0-9_$]*|[0-9]+|[^\s]", re.sub(r"//[^\n]*", "", text))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--row", type=int, choices=range(1, 14), help="one row, default all")
    parser.add_argument("--output", type=Path, help="new directory to receive the generated Verilog")
    args = parser.parse_args()
    with (HERE.parent / "tables/table8.tsv").open(encoding="utf-8", newline="") as handle:
        rows = list(csv.DictReader(handle, delimiter="\t"))
    if args.output:
        args.output.mkdir(parents=True, exist_ok=False)
    seen = set()
    for row in rows:
        name = row["lut"]
        if name in seen or (args.row and int(row["row"]) != args.row):
            continue
        seen.add(name)
        design = HERE / "designs" / name
        n = int(row["n"])
        table = bytes.fromhex((design / "truth.hex").read_text())
        if n == 6:
            network = six_bit_network(name, table)
        else:
            network = gen_rom.gen(name.removeprefix("lut_"), n, table)
        generated = network.dump()
        if tokens(generated) != tokens((design / "source.v").read_text()):
            raise ValueError(f"{name} differs from the deposited gate list")
        if args.output:
            (args.output / (name + ".v")).write_text(generated, encoding="utf-8")
    print(f"PASS  {len(seen)} structural LUTs regenerated from their truth tables")


if __name__ == "__main__":
    main()
