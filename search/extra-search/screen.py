from pathlib import Path
from collections import Counter
import json
import numpy as np

root = Path(__file__).resolve().parent
source = root.parent/"core/04_rssb_inversion"
words = np.arange(256)
def rot(x,k): return ((x<<k)|(x>>(8-k)))&255
loc = np.array([rot(words,(-j)%8) for j in range(8)])
summary = []
perms = set()
for line in (source/"cands.txt").read_text().splitlines():
    ident,c1,c2,ic,oc,tt=line.split()
    bits=np.frombuffer(tt.encode(),dtype=np.uint8)-48
    s=np.sum(bits[loc]*(1<<np.arange(8))[:,None],axis=0).astype(int)
    assert sorted(s)==list(range(256))
    eligible=[]
    for k in range(8):
        t=rot(s,k)
        if np.array_equal(t[t],words):
            raw=bytes(t.astype(np.uint8))
            assert raw not in perms
            perms.add(raw)
            eligible.append(dict(rotation=k,fixed=int(np.sum(t==words))))
    if eligible:
        summary.append(dict(id=int(ident),rotations=eligible, generator=tt))
assert len((source/"cands.txt").read_text().splitlines())==1024
(root/"inversion").mkdir(exist_ok=True)
(root/"inversion/screen.json").write_text(json.dumps(summary,indent=2)+"\n")
print("representatives",len(summary),"involutions",len(perms),"fixed-point histogram",
      dict(sorted(Counter(i['fixed'] for row in summary for i in row['rotations']).items())))
print("IDs",[row['id'] for row in summary])
