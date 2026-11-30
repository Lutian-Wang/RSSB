"""Reproduce the four fixed-netlist size sweeps. Run on Linux with licensed DC and Icarus."""
import csv
from decimal import Decimal, ROUND_HALF_UP
import json
import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
os.chdir(ROOT)
os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
os.nice(10)
os.makedirs('logs', exist_ok=True)
os.makedirs('results', exist_ok=True)
dc = shlex.split(os.environ.get('DESIGN_COMPILER','dc_shell'))
lib = os.environ['NANGATE_SIM']
assert Path(os.environ['NANGATE_DB']).is_file() and Path(lib).is_file()
designs = [('r2_152652_844301',212), ('lut_r2_152652_844301',364),
           ('id92_6366_rot1',240), ('lut_id92_6366_rot1',364)]
sweep = []
checks = []

def one_decimal(value):
    return float(value.quantize(Decimal('0.1'), rounding=ROUND_HALF_UP))

def test(top, net):
    with tempfile.TemporaryDirectory(dir=ROOT) as scratch:
        image = str(Path(scratch)/'test.vvp')
        subprocess.run(['iverilog','-g2012','-s','tb','-o',image,lib,str(net),'v/tb_'+top+'.v'],check=True)
        result = subprocess.check_output(['vvp','-n',image],universal_newlines=True)
    assert 'PASS '+top+' 256/256' in result
    checks.append({'design':top,'netlist':str(net),'inputs_checked':256})
    print('Simulation',str(net),'256/256 PASS',flush=True)

def trial(top, target, repeat=False):
    tag = '{}_{}ps{}'.format(top,target,'_repeat' if repeat else '')
    report = Path('results')/tag
    log = Path('logs')/(tag+'.log')
    command = 'set MODE size; set MAXD {:.6f}; set TAG {}; set V v/{}.v; set TOP {}'.format(target/1000,tag,top,top)
    if not (report/'mapped.v').exists() or not log.is_file():
        with log.open('w') as stream:
            subprocess.run(dc+['-f','push_one.tcl','-x',command],stdout=stream,stderr=subprocess.STDOUT,timeout=150,check=True)
    console = log.read_text(errors='replace')
    if re.search(r'(?im)^Error:', console) or not (report/'mapped.v').is_file():
        raise RuntimeError('DC failed for '+tag+'; see '+str(log))
    timing = (report/'timing.rpt').read_text()
    area = (report/'area.rpt').read_text()
    assert 'No wire load specified' in area and 'wlm=cleared' in (report/'run.log').read_text()
    status = re.search(r'slack \((MET|VIOLATED)\)\s+([-+.\d]+)',timing)
    arrival = Decimal(re.search(r'data arrival time\s+([.\d]+)',timing)[1])*1000
    slack = Decimal(status[2])*1000
    assert abs(arrival+slack-target)<=Decimal('0.15')
    area_um2 = Decimal(re.search(r'Total cell area:\s+([\d.]+)',area)[1])
    count = int(re.search(r'Number of cells:\s+(\d+)',area)[1])
    row = dict(design=top,target_ps=target,status=status[1],arrival_ps=one_decimal(arrival),slack_ps=float(slack),
               area_um2=float(area_um2),area_GE=one_decimal(area_um2/Decimal('0.798')),cells=count,tag=tag)
    if not any(r['tag']==tag for r in sweep):
        sweep.append(row)
        with open('sweep.tsv','w',newline='') as out:
            writer=csv.DictWriter(out,fieldnames=list(row),delimiter='\t')
            writer.writeheader()
            writer.writerows(sweep)
        print(tag,row['status'],row['arrival_ps'],'ps',row['area_GE'],'GE',flush=True)
    return row

def boundary(top, start):
    target=start
    while trial(top,target)['status']!='MET':
        target+=12
        assert target<=500
    while trial(top,target)['status']=='MET':
        target-=12
        assert target>=50
    while trial(top,target)['status']=='VIOLATED':
        target+=2
    chosen=trial(top,target)
    prev=trial(top,target-2)
    assert prev['status']=='VIOLATED' and chosen['status']=='MET'
    for old in [prev,chosen]:
        again=trial(top,old['target_ps'],repeat=True)
        for key in ['status','arrival_ps','slack_ps','area_um2','cells']:
            assert again[key]==old[key],(old,again)
    return chosen

if __name__=='__main__':
    selected=[]
    for top,seed in designs:
        test(top,Path('v')/(top+'.v'))
        row=boundary(top,seed)
        test(top,Path('results')/row['tag']/'mapped.v')
        selected.append(row)
        Path('chosen.json').write_text(json.dumps(selected,indent=2)+'\n')
        Path('simulations.json').write_text(json.dumps(checks,indent=2)+'\n')
    print('All four measurements completed.',flush=True)
