"""Rebuild and replay the four experimental groups in a fresh directory."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess

here=Path(__file__).resolve().parent
pkg=here.parent/"core"
lib5=pkg/"02_exact_search/out/l115.bin"
lib4=pkg/"03_joint_search/code/lib_LN_c0.bin"
include=pkg/"03_joint_search/code"
p=argparse.ArgumentParser()
p.add_argument("case",choices=["byte","small","apn","rssb"])
p.add_argument("directory",type=Path,help="A new or empty directory for the replay")
args=p.parse_args()
folder=args.directory.resolve()
if folder.exists() and any(folder.iterdir()):p.error("Choose a new or empty replay directory.")
folder.mkdir(parents=True,exist_ok=True)
compiler=shutil.which("g++")
if not compiler:raise SystemExit("C++20 g++ is required for a search replay.")
env={**os.environ,"OMP_NUM_THREADS":"1","OMP_THREAD_LIMIT":"1","OPENBLAS_NUM_THREADS":"1"}
def build(name,source=None,openmp=False):
    output=folder/(name+(".exe" if os.name=="nt" else ""))
    cmd=[compiler,"-O3","-march=native","-std=c++20","-I",str(include)]
    if openmp:cmd.append("-fopenmp")
    if os.name=="nt":cmd.append("-static")
    subprocess.run(cmd+[str(source or here/(name+".cpp")),"-o",str(output)],env=env,check=True)
    return output
def run(name,cmd,all_times=False):
    print(name,flush=True);local={**env}
    if all_times:local["RSSB_VERIFY_ALL_TIMES"]="1"
    with (folder/(name+".txt")).open("w",encoding="utf-8") as f:
        subprocess.run(list(map(str,cmd)),stdout=f,stderr=subprocess.STDOUT,check=True,env=local)
def words(path):
    blob=path.read_bytes()
    return blob.decode("utf-16" if blob.startswith(b"\xff\xfe") else "utf-8")
if args.case=="byte":
    fit=build("fit");joint=build("joint")
    rows={r["id"]:r for r in json.loads((here/"inversion/screen.json").read_text())}
    for ident,restart in [(92,7),(774,52)]:
        filename=folder/f"id{ident}_6366.res"
        seed=1737921+ident*179+6366
        run(f"fit-{ident}",[fit,lib4,180538,"6366",rows[ident]["generator"],seed,restart,1,4000000,"-",filename])
        assert words(filename)==words(here/"inversion"/filename.name)
    filename=folder/"r2_152652_844301.res"
    run("joint-844301",[joint,lib4,152652,"666",8,64,0,844301,4500000,
                         pkg/"03_joint_search/results/rs153_fwd/result.res",filename])
    assert words(filename)==words(here/"joint"/filename.name)
elif args.case=="rssb":
    rs=build("rs1");pair=build("pair6");multi=build("multi6")
    for n in [6,7]:run(f"r1-{n}",[rs,lib5,n,folder/f"r1-{n}.hits"])
    run("r2-six-exact",[pair,lib5,folder/"r2-six.hits",8])
    for r in [2,3]:run(f"search-r{r}",[multi,lib5,r,650,3500,folder/"r1-6.hits",folder/f"multi-r{r}.hits"])
elif args.case=="small":
    small=build("small");alg=build("algorithm1");solver=build("fast5")
    for n in [3,4]:
        run(f"involutions-{n}",[small,n,lib4])
        run(f"algorithm1-{n}",[alg,n,1000000 if n==3 else 82585,lib4])
    run("involutions-4-degree3",[small,4,lib4,3])
    run("algorithm1-4-degree3",[alg,4,87247,lib4,3])
    vals={round(1000*float(v)) for v in re.findall(r"t=\s*([0-9.]+)",words(pkg/"02_exact_search/logs/l115.log"))}
    vals|={t+22048 for t in vals}
    for u,l,low,upper in [(8,16,87350,87350),(6,16,93188,93188),(4,16,93188,97953),(4,12,93188,100069)]:
        if u>4:
            tag=f"all-{u}-{l}";run(tag,[solver,lib5,upper-1,u,l,0,1,folder/(tag+".hits"),folder/(tag+".log")],True)
            assert "END hit=0" in words(folder/(tag+".log"))
        for t in sorted(q for q in vals if low<=q<=upper):
            tag=f"layer-{u}-{l}-{t}";run(tag,[solver,lib5,t,u,l,0,1,folder/(tag+".hits"),folder/(tag+".log")])
            assert f"END hit={int(t==upper)}" in words(folder/(tag+".log"))
else:
    original=(pkg/"02_exact_search/src/lib5.cpp").read_text()
    bottom=folder/"bottom.cpp";bottom.write_text(original.replace("const bool top = t > TMAX-D_N2;","const bool top = false;"))
    generator=build("bottom",bottom,True);family=build("field_family");solver=build("apn_cost");roots=build("apn_roots")
    bottom=folder/"bottom99.bin";tuples=folder/"tuples.bin";want=folder/"words.bin"
    run("bottom99",[generator,"99.000",bottom,1])
    run("involutions",[family,tuples,want])
    for t in [115235,115236]:
        run(f"search-{t}",[solver,t,bottom,lib5,want,tuples,folder/f"{t}.hits",folder/f"{t}.log"])
        assert f"END hit={int(t==115236)}" in words(folder/f"{t}.log")
    run("roots",[roots,115236,bottom,lib5,folder/"115236.hits",folder/"exact.roots"])
    assert words(folder/"exact.roots")==words(here/"apn-exact.roots")
print("Verified replay in",folder)
