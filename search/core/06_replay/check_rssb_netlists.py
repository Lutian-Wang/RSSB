import re
import sys
from pathlib import Path


ALL_INPUTS = (1 << 256) - 1
DELAYS = {"INV": 22048, "NAND2": 27886, "NAND3": 34767, "NAND4": 44487,
          "OAI21": 32651, "OAI22": 54596, "NOR2": 40650}


def evaluate_gate(kind, pins):
    if kind == "INV":
        result = pins["A"]
    elif kind.startswith("NAND"):
        result = ALL_INPUTS
        for bit in range(1, 1 + int(kind[-1])):
            result &= pins[f"A{bit}"]
    elif kind == "NOR2":
        result = pins["A1"] | pins["A2"]
    elif kind == "OAI21":
        result = (pins["B1"] | pins["B2"]) & pins["A"]
    elif kind == "OAI22":
        result = (pins["A1"] | pins["A2"]) & (pins["B1"] | pins["B2"])
    else:
        raise ValueError(kind)
    return result ^ ALL_INPUTS


def evaluate_netlist(path):
    signal = {f"x[{bit}]": sum(((value >> bit) & 1) << value for value in range(256))
              for bit in range(8)}
    arrival = dict.fromkeys(signal, 0)
    outputs = {}
    cells = 0
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        gate = re.fullmatch(r"\s*(\w+)_X1\s+\w+\s*\((.*?)\);", line)
        if gate:
            kind, connections = gate.groups()
            ports = dict(re.findall(r"\.(\w+)\(([^)]+)\)", connections))
            output = ports.pop("ZN")
            assert output not in signal
            signal[output] = evaluate_gate(kind, {pin: signal[source] for pin, source in ports.items()})
            arrival[output] = DELAYS[kind] + max(arrival[source] for source in ports.values())
            cells += 1
        else:
            assignment = re.fullmatch(r"\s*assign y\[(\d+)\]\s*=\s*(\w+)\s*;", line)
            if assignment:
                bit, source = assignment.groups()
                outputs[int(bit)] = source
    assert sorted(outputs) == list(range(8))
    sbox = [sum(((signal[source] >> value) & 1) << bit for bit, source in outputs.items())
            for value in range(256)]
    return sbox, cells, max(arrival[source] for source in outputs.values())


def logged_lut(path):
    line, = [line for line in Path(path).read_text(encoding="utf-8").splitlines()
             if line.startswith("S = ")]
    return list(map(int, line[4:].split()))


if __name__ == "__main__":
    forward, count, cost = evaluate_netlist(sys.argv[1])
    inverse, inverse_count, inverse_cost = evaluate_netlist(sys.argv[2])
    assert (count, cost, inverse_count, inverse_cost) == (856, 180538, 880, 182654)
    raw_inverse = logged_lut(sys.argv[4])
    assert forward == logged_lut(sys.argv[3])
    assert inverse == [((value << 3) | (value >> 5)) & 255 for value in raw_inverse]
    assert all(inverse[forward[value]] == value and forward[inverse[value]] == value
               for value in range(256))
    print("PASS: replayed both X1 Verilog netlists on all 256 inputs with the M1-M5 cell model.")
    print(f"S: {count} cells, {cost / 1000:.3f} ps; S^-1: {inverse_count} cells, {inverse_cost / 1000:.3f} ps.")
    print("PASS: both compositions are identity. The real inverse wiring rotates id 962 outputs left by 3 bits.")
