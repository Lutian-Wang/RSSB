"""Repeat the published timing boundary for both implementations in one Table 8 row."""
import argparse
import csv
from decimal import Decimal
import os
from pathlib import Path
import shutil
import subprocess
import sys

sys.dont_write_bytecode=True
HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
sys.path.insert(0,str(ROOT))
from verify_artifact import read_tsv,area_ps

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--row',type=int,required=True,choices=range(1,15))
    p.add_argument('--output',type=Path,required=True,help='a new or empty output directory')
    p.add_argument('--dc',default='dc_shell',help='Design Compiler executable or site launcher')
    p.add_argument('--bash-launcher',action='store_true',help='run a shell-script DC launcher through bash')
    p.add_argument('--db',type=Path,default=HERE/'Nangate45/liberty/NangateOpenCellLibrary_typical.db')
    args=p.parse_args()
    root=args.output.resolve()
    if root.exists() and any(root.iterdir()):p.error('choose a new or empty output directory')
    if not args.db.is_file():p.error('timing library not found')
    root.mkdir(parents=True,exist_ok=True)
    rows=read_tsv('tables/table8.tsv')
    row=rows[args.row-1]
    runs={r['design']:r for r in read_tsv('hardware/runs.tsv')}
    if hasattr(os,'sched_setaffinity'):os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for f in ['setup.tcl','push_one.tcl']:shutil.copyfile(HERE/'fixed-netlist'/f,root/f)
    # Tcl reads paths directly from the environment, including directory names containing spaces.
    preamble='set TOP $::env(REPLAY_TOP); set TAG $::env(REPLAY_TAG); set V $::env(REPLAY_V); set MAXD $::env(REPLAY_MAXD); set MODE size'
    for name in (row['circuit'],row['lut']):
        record=runs[name]
        for target,status in [(int(record['target_ps'])-2,'VIOLATED'),(int(record['target_ps']),'MET')]:
            tag=f'{name}_{target}ps'
            env={**os.environ,'NANGATE_DB':str(args.db.resolve()),'REPLAY_TOP':record['top'],'REPLAY_TAG':tag,
                 'REPLAY_V':str(HERE/'designs'/name/'source.v'),'REPLAY_MAXD':f'{target/1000:.6f}'}
            command=(['bash'] if args.bash_launcher else [])+[args.dc,'-f','push_one.tcl','-x',preamble]
            log=root/(tag+'.log')
            with log.open('wb') as out:
                subprocess.run(command,cwd=root,env=env,stdout=out,stderr=subprocess.STDOUT,check=True)
            if any(line.startswith('Error:') for line in log.read_text(errors='replace').splitlines()):
                raise RuntimeError(f'See {log}')
            observed=area_ps(root/'results'/tag,status,target)
            print(name,target,status,*observed,flush=True)
            if status=='MET':
                expected=Decimal(record['arrival_ps']),Decimal(record['area_GE'])
                if observed!=expected:
                    raise RuntimeError(f'{name} differs from the recorded {expected}. Reports are in {root}.')

if __name__=='__main__':main()
