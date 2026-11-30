from pathlib import Path
import re,subprocess,sys
base=Path(__file__).resolve().parent
orig=base.parent/"core/02_exact_search"
vals={int(round(1000*float(v))) for v in re.findall(r"t=\s*([0-9.]+)",(orig/"logs/l115.log").read_text())}
vals|={v+22048 for v in vals}
l,start,end=map(int,sys.argv[1:4]);u=int(sys.argv[4]) if len(sys.argv)>4 else 4
folder=base/"levels";folder.mkdir(exist_ok=True)
for t in sorted(v for v in vals if start<=v<=end):
    h=folder/f"u{u}-l{l}-{t}.hits";p=h.with_suffix(".log")
    if h.exists() and h.stat().st_size:break
    if p.exists() and "END hit=0" in p.read_text():continue
    subprocess.run([str(base/"fast5-new.exe"),str(orig/"out/l115.bin"),str(t),str(u),str(l),"0","1",str(h),str(p)],check=True)
    print(t,p.read_text().splitlines()[-1],flush=True)
    if h.stat().st_size:break
