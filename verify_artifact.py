"""Verify Tables 1-8, Figure 3, gate-level circuits, and hardware synthesis reports."""
import argparse
import csv
from contextlib import nullcontext
from decimal import Decimal, ROUND_HALF_UP
from functools import lru_cache
import hashlib
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
from zipfile import ZipFile

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / 'checks'))
from model import DELAY, graph, evaluate, properties, rotation_step, check_path, inverse


def read_tsv(path):
    with (ROOT / path).open(encoding='utf8', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


@lru_cache(None)
def circuit(path, n):
    g = graph(ROOT / path, n)
    s, t = evaluate(g)
    return g, s, t, properties(s)


def truth(name):
    return list(bytes.fromhex((ROOT / name).read_text()))


def triple(p):
    return ','.join(str(p[k]) for k in ('du', 'L', 'dmin'))


def model_checks():
    for row in read_tsv('tables/table2.tsv'):
        assert DELAY[row['cell']] == int(row['delay_fs']) == int(1000 * Decimal(row['delay_ps']))
    print('PASS  Table 2: cell delays')

    for row in read_tsv('tables/table3.tsv'):
        n = int(row['n'])
        N = 1 << n
        seen = set()
        counts = {}
        for x in range(N):
            if x not in seen:
                orbit = {((x << k) | (x >> (n - k))) & (N - 1) for k in range(n)}
                seen.update(orbit)
                counts[len(orbit)] = counts.get(len(orbit), 0) + 1
        permutations = math.prod(math.factorial(c) * k ** c for k, c in counts.items())
        assert sum(counts.values()) == int(row['orbits']) and permutations == int(row['RSSBs'])
        assert counts == {int(k): v for k, v in json.loads(row['length_counts']).items()}
        assert f'{math.log2(permutations):.1f}' == row['log2_RSSBs']
        assert f'{math.log2(math.factorial(N)):.1f}' == row['log2_permutations']
    print('PASS  Table 3: orbit and RSSB counts')

    for tab in [1, 4, 6]:
        rows = read_tsv(f'tables/table{tab}.tsv')
        for row in rows:
            n = int(row.get('n', 8))
            g, s, t, p = circuit(row['netlist'], n)
            assert truth(row['truth']) == s
            assert triple(p) == (row.get('triple') or row['witness_triple'])
            assert Decimal(row.get('model_ps') or row['minimum_ps']) * 1000 == t
            if tab == 1:
                assert p['invol'] == (row['involutive'] == 'Yes')
            if tab == 4:
                assert rotation_step(s, n) == int(row['r'])
            if tab == 6:
                assert p['du'] <= int(row['U']) and p['L'] <= int(row['Lambda']) and p['dmin'] == int(row['dmin'])
        print(f'PASS  Table {tab}: {len(rows)} model witnesses')

    for row in read_tsv('tables/table5.tsv'):
        g, s, t, p = circuit(row['forward_netlist'], 8)
        assert truth(row['forward_truth']) == s and triple(p) == row['triple'] and t == Decimal(row['model_ps']) * 1000
        assert len(g['gates']) == int(row['cells']) and check_path(g, row['critical_path'].split('-'))
        assert rotation_step(s, 8) == int(row['r']) and p['invol'] == (row['involutive'] == 'Yes')
        back = inverse(s)
        assert truth(row['inverse_truth']) == back and properties(back)['dmin'] == int(row['inverse_dmin'])
        if row['inverse_netlist']:
            _, inv_s, inv_t, _ = circuit(row['inverse_netlist'], 8)
            assert inv_s == back and inv_t == Decimal(row['inverse_model_ps']) * 1000
        else:
            assert row['inverse_model_ps'] == '--'
    print('PASS  Table 5: 8 forward mappings, inverse truth tables and inverse circuits')

    with ZipFile(ROOT / 'comparisons/search/ras-results.zip') as ras:
        reference_rows = read_tsv('tables/table6-references.tsv')
        assert len(reference_rows) == 8
        for row in reference_rows:
            if row['reference'] == 'JCL25':
                lines = (ROOT / 'comparisons/table6/JCL25-12GE.txt').read_text().splitlines()
                base = 10
            else:
                lines = ras.read(row['collection_member']).decode().splitlines()
                base = 16
            raw = [int(v, base) for v in lines[int(row['line']) - 1].strip().strip(',').split(',')]
            _, s, t, p = circuit(row['netlist'], int(row['n']))
            c, b = int(row['input_xor']), int(row['output_xor'])
            assert s == [raw[x ^ c] ^ b for x in range(len(raw))] == truth(row['truth'])
            assert p['du'] <= int(row['U']) and p['L'] <= int(row['Lambda']) and triple(p) == row['triple']
            assert t == 1000 * Decimal(row['model_ps'])
    print('PASS  Table 6 references: 8 exact reference entries traced to released truth tables')

    rows = read_tsv('tables/table7.tsv')
    for row in rows:
        for side in ['reference', 'our']:
            path = row[side + '_net']
            g = json.loads((ROOT / path).read_text())
            _, s, t, p = circuit(path, g['inputs'])
            saved = json.loads((ROOT / path.replace('-net.json', '-map.json')).read_text())
            assert t == Decimal(row[side + '_ps']) * 1000 and s == saved['mapping']
            assert triple(p) == row[side + '_triple'] and p['invol'] == (row['involutive'] == 'Yes')
        assert Decimal(row['delta_ps']) == Decimal(row['our_ps']) - Decimal(row['reference_ps'])
    print(f'PASS  Table 7: {len(rows)} circuit pairs')

    four_inputs = read_tsv('tables/four-input-enumeration.tsv')
    assert len(four_inputs) == 4
    for row in four_inputs:
        _, s, t, p = circuit(row['netlist'], int(row['n']))
        assert s == truth(row['truth'])
        assert (p['du'], p['L'], p['dmin']) == tuple(int(row[k]) for k in ('DU', 'L', 'dmin'))
        assert t == Decimal(row['model_ps']) * 1000
    print('PASS  4-input single-primitive enumeration witnesses (n=5..8)')

    for row in read_tsv('figures/figure3.tsv'):
        _, _, t, p = circuit(row['netlist'], 8)
        assert t == Decimal(row['model_ps']) * 1000 and triple(p) == ','.join(row[k] for k in ['DU', 'L', 'dmin'])
    print('PASS  Figure 3: all 10 plotted designs')


def area_ps(folder, state, goal):
    timing = (folder / 'timing.rpt').read_text()
    area = (folder / 'area.rpt').read_text()
    run = (folder / 'run.log').read_text()
    assert 'wlm=cleared' in run and 'No wire load specified' in area
    slack = re.search(r'slack \((MET|VIOLATED)\)\s+([-.\d]+)', timing)
    assert slack and slack[1] == state, (folder, state)
    arrival = Decimal(re.search(r'data arrival time\s+([\d.]+)', timing)[1]) * 1000
    assert abs(arrival + Decimal(slack[2]) * 1000 - goal) <= Decimal('0.15')
    geom = Decimal(re.search(r'Total cell area:\s+([\d.]+)', area)[1]) / Decimal('0.798')
    return arrival, geom.quantize(Decimal('.1'), rounding=ROUND_HALF_UP)


def simulate(row, folder, scratch):
    width = int(row['n'])
    top = row['top']
    total = 1 << width
    shutil.copyfile(folder / 'truth.hex', scratch / 'truth.hex')
    tb = scratch / 'tb.v'
    tb.write_text(f'''`timescale 1ns/1ps
module tb;
  reg [{width-1}:0] x; wire [{width-1}:0] y;
  reg [{width-1}:0] expected [0:{total-1}]; integer i;
  {top} dut(.x(x),.y(y));
  initial begin
    $readmemh("truth.hex",expected);
    for (i=0;i<{total};i=i+1) begin
      x=i; #1;
      if (y!==expected[i]) $fatal(1,"input %h got %h expected %h",x,y,expected[i]);
    end
    $display("PASS {total}"); $finish;
  end
endmodule
''', encoding='ascii')
    env = {**os.environ, 'TMP': str(scratch), 'TEMP': str(scratch), 'TMPDIR': str(scratch)}
    cells = ROOT / 'hardware/Nangate45/verilog/NangateOpenCellLibrary.v'
    for net in ['source.v', 'sized.v']:
        subprocess.run(['iverilog', '-g2012', '-s', 'tb', '-o', 'sim.vvp', str(cells), str(folder / net), 'tb.v'], cwd=scratch, env=env, check=True)
        log = subprocess.check_output(['vvp', '-n', 'sim.vvp'], cwd=scratch, env=env, text=True)
        assert f'PASS {total}' in log, (top, net)


def hardware_checks(hdl):
    if hdl and not all(shutil.which(p) for p in ['iverilog', 'vvp']):
        raise SystemExit('Icarus Verilog (iverilog and vvp) is required for --hdl')
    timings = {}
    vectors = 0
    with (tempfile.TemporaryDirectory() if hdl else nullcontext()) as tmp:
        for r in read_tsv('hardware/runs.tsv'):
            name = r['design']
            folder = ROOT / 'hardware/designs' / name
            target = int(r['target_ps'])
            data = bytes(truth(folder / 'truth.hex'))
            assert len(data) == 1 << int(r['n']) and len(set(data)) == len(data)
            assert hashlib.sha256(data).hexdigest() == r['truth_sha256']
            time, area = area_ps(folder / 'passing', 'MET', target)
            area_ps(folder / 'tighter', 'VIOLATED', target - 2)
            assert (time, area) == (Decimal(r['arrival_ps']), Decimal(r['area_GE'])), name
            timings[name] = (time, area, data)
            if hdl:
                simulate(r, folder, Path(tmp))
                vectors += len(data) * 2
    rows = read_tsv('tables/table8.tsv')
    networks = {r['id']: r for r in read_tsv('tables/table5.tsv')}
    byte_links = {7: ('rs153_fwd', 'forward'), 8: ('r2_152652_844301', 'forward'),
                  9: ('inversion_926', 'forward'), 10: ('inversion_926', 'inverse'),
                  11: ('id92_6366_rot1', 'forward')}
    for r in rows:
        a, ag, s = timings[r['circuit']]
        b, bg, lut = timings[r['lut']]
        assert s == lut and hashlib.sha256(s).hexdigest() == r['truth_sha256']
        assert (a, ag, b, bg) == tuple(Decimal(r[k]) for k in ['circuit_ps', 'circuit_GE', 'lut_ps', 'lut_GE'])
        assert (100 * (1 - a / b)).quantize(Decimal('.1'), rounding=ROUND_HALF_UP) == Decimal(r['delay_reduction_percent'])
        if int(r['row']) in byte_links:
            key, direction = byte_links[int(r['row'])]
            assert bytes(truth(networks[key][direction + '_truth'])) == s
    print(f'PASS  Table 8: {len(rows)} circuit/LUT pairs, {len(timings)} implementations, passing/tighter DC reports')
    if hdl:
        print(f'PASS  {2 * len(timings)} HDL simulations, {vectors} input/output comparisons')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--hdl', action='store_true', help='simulate all Table 8 source and sized Verilog netlists')
    args = parser.parse_args()
    model_checks()
    hardware_checks(args.hdl)
