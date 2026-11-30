from pathlib import Path
import subprocess
base=Path(__file__).resolve().parent
folder=base/"joint";folder.mkdir(exist_ok=True)
src=base.parent/"core/03_joint_search"
goals=[(152652,8,64,0,"666","rs153_fwd"),(175773,6,56,1,"666","rs176_invol"),
       (150003,8,64,0,"636","rs150_weak")]
for repeat in range(10):
    for t,u,l,i,shape,seedfile in goals:
        seed=690011+repeat*273+t
        out=folder/f"r2_{t}_{seed}.res"
        cmd=[base/"joint.exe",src/"code/lib_LN_c0.bin",str(t),shape,str(u),str(l),str(i),str(seed),
             "4500000",src/"results"/seedfile/"result.res",out]
        p=subprocess.run(list(map(str,cmd)),capture_output=True,text=True,check=True)
        with (folder/"campaign.log").open("a") as f:f.write(p.stdout)
        print(p.stdout.strip(),flush=True)
