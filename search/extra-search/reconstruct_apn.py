"""Reconstruct and independently time an APN involution from five root decompositions."""
import sys
from small_witnesses import BASE,Builder,Net,verify_generic,properties
import json

def export(roots):
    lines=roots.read_text().splitlines()
    table=list(map(int,lines[0].split()[1:]))
    cells=[list(map(int,s.split()[1:])) for s in lines[1:]]
    assert [c[0] for c in cells]==list(range(5))
    needed={w for _,_,*children in cells for w in children}
    needed|={w^0xffffffff for w in needed}
    builder=Builder(needed,BASE/"bottom99.bin")
    folder=BASE/"witnesses";name="i5_apn_exact";net=Net(5,name)
    for j,gate,*children in cells:
        inputs=[builder.make(net,w,list(range(5))) for w in children]
        signal=net.add(gate,inputs) if gate else inputs[0]
        net.lines.append(f"  assign y[{j}] = {signal};")
    net.save(folder);(folder/f"{name}.hex").write_text("".join(f"{x:02x}\n" for x in table))
    arr,count=verify_generic(folder/f"{name}.v",table);du,lin,deg,r,inv,fp=properties(table)
    assert (du,lin,deg,inv)==(2,12,4,True)
    row=dict(name=name,n=5,du=du,linearity=lin,dmin=deg,r=r,involutive=inv,fp=fp,latency_fs=max(arr),coordinate_fs=arr,cells=count)
    target=folder/"small.json";old=json.loads(target.read_text());old=[v for v in old if v["name"]!=name]
    target.write_text(json.dumps(old+[row],indent=2)); print(row)

if __name__=="__main__":
    from pathlib import Path
    export(Path(sys.argv[1]))
