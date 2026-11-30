import json,os,re,subprocess,time
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from threading import Lock

root=Path(__file__).resolve().parent
folder=root/"inversion"
pkg=root.parent/"core/04_rssb_inversion"
info=json.loads((folder/"screen.json").read_text())
scores={}
for line in (pkg/"hits/screen_180.538_600k.log").read_text().splitlines():
    m=re.search(r"(\d+)\s+.*?hd=(\d+)",line)
    if m:scores[int(m[1])]=int(m[2])
info.sort(key=lambda x:(x['id']!=774,scores.get(x['id'],90),x['id']))
mu=Lock()
def job(item):
    row,shape,r=item
    name=row["id"]
    hit=folder/f"id{name}_{shape}.res"
    if (folder/"verified-target").exists() or hit.exists():return
    warm=pkg/f"out/id{name}_182.654.res"
    cmd=[str(root/"fit.exe"),str(pkg/"data/lib_LN_c0.bin"),"180538",shape,row["generator"],
          str(1737921+name*179+int(shape)),str(r),"1","4000000",
          str(warm) if warm.exists() and shape=="6636" else "-",str(hit)]
    tick=time.perf_counter()
    proc=subprocess.run(cmd,capture_output=True,text=True,check=True)
    idx,hd,it=map(int,proc.stdout.strip().split())
    with mu:
        with (folder/"restarts.log").open("a") as f:
            f.write(f"{name} {shape} {idx} {hd} {it} {time.perf_counter()-tick:.3f}\n")
        if hd==0: print("HIT",name,shape,r,flush=True)
if __name__=="__main__":
    jobs=[]
    for r in range(100):
        shape=("6636","6663","6366","6636","6636")[r%5]
        for row in info:jobs.append((row,shape,r))
    with ThreadPoolExecutor(max_workers=2) as pool:list(pool.map(job,jobs))
    print("End of inversion campaign",flush=True)
