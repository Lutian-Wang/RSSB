"""Verify the exported Verilog and HEX tables without the search code or libraries."""
import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import tempfile
from collections import Counter
from pathlib import Path


DELAYS = {"INV": 22048, "NAND2": 27886, "NOR2": 40650, "NAND3": 34767,
          "NAND4": 44487, "OAI21": 32651, "OAI22": 54596}
ALL = (1 << 256) - 1
PORT = re.compile(r"\.(\w+)\(([^)]+)\)")
GATE = re.compile(r"(\w+)_X1\s+\w+\s+\((.*)\);")
OUTPUT = re.compile(r"assign y\[(\d)\] = (\S+);")


def gate_value(cell, pins):
    if cell == "INV":
        return ALL ^ pins["A"]
    if cell == "NOR2":
        return ALL ^ (pins["A1"] | pins["A2"])
    if cell.startswith("NAND"):
        value = ALL
        for pin in pins.values():
            value &= pin
        return ALL ^ value
    if cell == "OAI21":
        return ALL ^ (pins["A"] & (pins["B1"] | pins["B2"]))
    if cell == "OAI22":
        return ALL ^ ((pins["A1"] | pins["A2"]) & (pins["B1"] | pins["B2"]))
    raise ValueError(cell)


def simulate(path):
    values = {f"x[{i}]": sum(((x >> i) & 1) << x for x in range(256)) for i in range(8)}
    arrivals = dict.fromkeys(values, 0)
    coords, times, counts = {}, {}, Counter()
    for line in path.read_text().splitlines():
        line = line.strip()
        if m := GATE.fullmatch(line):
            cell = m[1]
            ports = dict(PORT.findall(m[2]))
            out = ports.pop("ZN")
            assert out not in values
            values[out] = gate_value(cell, {k: values[v] for k,v in ports.items()})
            arrivals[out] = DELAYS[cell] + max(arrivals[v] for v in ports.values())
            counts[cell] += 1
        elif m := OUTPUT.fullmatch(line):
            i = int(m[1])
            assert i not in coords
            coords[i], times[i] = values[m[2]], arrivals[m[2]]
        elif not (line.startswith(("module ", "wire ")) or line == "endmodule"):
            raise ValueError(line)
    assert set(coords) == set(range(8))
    lookup = [sum(((coords[i] >> x) & 1) << i for i in range(8)) for x in range(256)]
    return lookup, [times[i] for i in range(8)], dict(counts)


def inspect(s):
    assert sorted(s) == list(range(256))
    du = 0
    for a in range(1,256):
        counts = Counter(s[x] ^ s[x ^ a] for x in range(256))
        b, count = counts.most_common(1)[0]
        if count > du:
            du, worst_ddt = count, [a,b]
    def component(values, mask):
        return sum(((v & mask).bit_count() % 2) << x for x, v in enumerate(values))
    characters = [component(range(256),a) for a in range(256)]
    coordinates = [component(s,1<<i) for i in range(8)]
    supports = [[k for k in range(8) if any(((s[x] ^ s[x ^ (1<<k)]) >> i) & 1
                                                for x in range(256))] for i in range(8)]
    mono_masks = [sum(1 << x for x in range(256) if x.bit_count()==k) for k in range(9)]
    lin, dmin = 0, 8
    for b in range(1,256):
        comp = 0
        for j,c in enumerate(coordinates):
            if b & (1<<j):
                comp ^= c
        for a,ch in enumerate(characters):
            w = 256-2*(ch ^ comp).bit_count()
            if abs(w) > lin:
                lin, worst_lat = abs(w), [a,b,w]
        anf = comp
        for j in range(8):
            anf ^= (anf << (1<<j)) & characters[1<<j]
        degree = max(k for k, mask in enumerate(mono_masks) if anf & mask)
        if degree < dmin:
            dmin, min_mask = degree,b
    def rol(x,k):
        return ((x << k) | (x >> (8-k))) & 255
    period = next(k for k in range(1,9) if all(s[rol(x,k)] == rol(s[x],k) for x in range(256)))
    return dict(du=du,linearity=lin,dmin=dmin,r=period,involutive=all(s[s[x]]==x for x in range(256)),
                essential_inputs=supports,attaining_ddt=worst_ddt,attaining_walsh=worst_lat,
                minimum_degree_output_mask=min_mask,truth_sha256=hashlib.sha256(bytes(s)).hexdigest())


def hdl_test(name, folder, models, bench):
    with tempfile.TemporaryDirectory(dir=folder) as temporary:
        artifact = Path(temporary) / "simulation.vvp"
        environment = {**os.environ, "TEMP": temporary, "TMP": temporary,"TMPDIR": temporary}
        compiler = shutil.which("iverilog")
        run = shutil.which("vvp")
        if not compiler or not run:
            raise FileNotFoundError("The HDL check requires both iverilog and vvp")
        subprocess.run([compiler,"-g2012","-s","tb",f"-DDUT={name}","-o",str(artifact),
                        str(models),f"{name}.v",str(bench)],cwd=folder,env=environment,check=True)
        result = subprocess.run([run,str(artifact),f"+lut={name}.hex"],cwd=folder,check=True,
                                env=environment,text=True,capture_output=True)
        assert "PASS 256/256" in result.stdout


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("directory",type=Path)
    parser.add_argument("--models",type=Path)
    args = parser.parse_args()
    folder = args.directory.resolve()
    reports = []
    for spec in json.loads((folder / "index.json").read_text()):
        name = spec["name"]
        truth, arrivals, counts = simulate(folder / f"{name}.v")
        assert truth == [int(x,16) for x in (folder / f"{name}.hex").read_text().split()]
        data = inspect(truth)
        for key in ("du","linearity","dmin","r"):
            assert data[key] == spec[key], (name,key,data[key],spec[key])
        assert max(map(len,data["essential_inputs"])) <= 5
        expected = [spec["generators"][j % spec["r"]]["delay_fs"] for j in range(8)]
        assert arrivals == expected and max(arrivals) == spec["delay_fs"] <= 115200
        if args.models:
            hdl_test(name, folder, args.models.resolve(), Path(__file__).with_name("tb.v").resolve())
        reports.append(dict(name=name,**data,delay_fs=max(arrivals),coordinate_fs=arrivals,
                            gates=counts,hdl_cases_passed=256 if args.models else None))
        print(f"{name}  DU {data['du']}  L {data['linearity']}  dmin {data['dmin']}  "
              f"r {data['r']}  {max(arrivals)/1000:.3f} ps  "
              f"essential inputs {list(map(len,data['essential_inputs']))}  involutive {data['involutive']}",
              flush=True)
    (folder / "verification.json").write_text(json.dumps(reports,indent=2)+"\n",encoding="utf-8")


if __name__ == "__main__":
    main()
