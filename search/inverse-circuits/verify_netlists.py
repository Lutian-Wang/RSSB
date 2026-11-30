"""Check the four exported gate netlists under M1--M5 and simulate both compositions."""
import argparse
import csv
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
# Delays in femtoseconds (Table 3). Primary inputs arrive at zero.
DELAYS = {'INV':22048, 'NAND2':27886, 'NAND3':34767, 'NAND4':44487,
          'OAI21':32651, 'OAI22':54596, 'NOR2':40650}
CASES = {
    'rs150_weak': ((12, 76, 6), 150003, 5),
    'rs153_fwd': ((8, 64, 6), 152652, 6),
    'rs158_fwd': ((8, 64, 7), 158490, 7),
    'rs176_fwd': ((8, 56, 6), 175773, 6),
}

def critical_path(path):
    text = path.read_text()
    cells = re.findall(r'^\s*(\w+)_X1\s+\w+\s*\((.*)\);',text,re.M)
    signals = {f'x[{i}]':(0, ()) for i in range(8)}
    for kind, nets in cells:
        pins = dict(re.findall(r'\.(\w+)\(([^)]+)\)',nets))
        out = pins.pop('ZN')
        assert out not in signals
        arrival, chain = max((signals[node] for node in pins.values()),key=lambda x:x[0])
        signals[out] = (arrival+DELAYS[kind], chain+(kind,))
    outputs = dict(re.findall(r'assign y\[(\d+)\]\s*=\s*(\w+);',text))
    assert set(outputs)==set(map(str,range(8)))
    paths = [signals[outputs[str(i)]] for i in range(8)]
    assert len({p[0] for p in paths})==1
    return paths[0][0], len(cells), paths[0][1]

def metrics(s):
    word = lambda bits: sum(int(b)<<i for i,b in enumerate(bits))
    linear = [word((a&x).bit_count()%2 for x in range(256)) for a in range(256)]
    components = [word((b&y).bit_count()%2 for y in s) for b in range(1,256)]
    lin = max(abs(256-2*(f^a).bit_count()) for f in components for a in linear)
    degree = 8
    for f in components:
        anf = [(f>>x)&1 for x in range(256)]
        for k in range(8):
            for x in range(256):
                if x & (1<<k): anf[x] ^= anf[x^(1<<k)]
        degree = min(degree,max(x.bit_count() for x in range(256) if anf[x]))
    du = 0
    for a in range(1,256):
        counts = [0]*256
        for x in range(256):counts[s[x]^s[x^a]] += 1
        du = max(du,max(counts))
    return du, lin, degree

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--lib',type=Path,default=ROOT/'cells.v')
    args=parser.parse_args()
    cells=args.lib.resolve()
    rows=[]
    for case,(triple,forward_fs,inverse_degree) in CASES.items():
        source=ROOT/case
        s=bytes.fromhex((source/'forward.hex').read_text())
        assert len(s)==len(set(s))==256
        sinv=bytes(s.index(x) for x in range(256))
        assert sinv!=s and bytes.fromhex((source/'inverse.hex').read_text())==sinv
        assert metrics(s)==triple and metrics(sinv)==(*triple[:2],inverse_degree)
        fdelay,_,_=critical_path(source/'forward.v')
        delay,gates,trace=critical_path(source/'inverse.v')
        assert fdelay==forward_fs and delay<=180538
        with tempfile.TemporaryDirectory() as temp:
            simulation=Path(temp)/'sim.vvp'
            subprocess.run(['iverilog','-g2012','-s','check_inverse',f'-DFORWARD={case}',
                            f'-DINVERSE={case}_inverse','-o',str(simulation),str(cells),
                            'forward.v','inverse.v',str(ROOT/'check_inverse.v')],cwd=source,check=True)
            run=subprocess.run(['vvp',str(simulation)],cwd=source,check=True,capture_output=True,text=True)
            assert run.stdout.startswith('PASS 256/256')
        print(case,f'forward {fdelay/1000:.3f} ps, inverse {delay/1000:.3f} ps, {gates} cells',run.stdout.splitlines()[0])
        rows.append([case,*triple,inverse_degree,f'{fdelay/1000:.3f}',f'{delay/1000:.3f}',gates,'-'.join(trace),256,256,256,256])
    with (ROOT/'verified.csv').open('w',newline='') as out:
        writer=csv.writer(out)
        writer.writerow('case,DU,L,dmin_forward,dmin_inverse,forward_ps,inverse_ps,inverse_cells,critical_path,forward_matches,inverse_matches,inverse_after_forward,forward_after_inverse'.split(','))
        writer.writerows(rows)

if __name__=='__main__':main()

