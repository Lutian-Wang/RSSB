from cones import *
for name,p,b in [
        ("r2_joint150",BASE/"joint/r2_152652_844301.res",150003),
        ("old_joint175",PKG/"03_joint_search/results/rs181_invol/result.res",175773),
        ("old_joint152",PKG/"03_joint_search/results/rs158_fwd/result.res",152652)]:
    original=p.read_text().splitlines()
    ts=[parse(s) for s in original[1:] if s.split()[0] in ("C","C0","C1")]
    new=[improve(t,b) for t in ts]
    print(name,"initial",[delay(t) for t in ts],"final",[delay(t) for t in new],flush=True)
    if max(map(delay,new))<=b:
        (BASE/"joint"/(name+".res")).write_text(original[0]+"\n"+"\n".join(
            ("C" if len(new)==1 else "C"+str(i))+" "+serial(t) for i,t in enumerate(new))+"\n")
