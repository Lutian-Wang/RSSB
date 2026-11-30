from auditlib import *
from itertools import combinations
for n,target in [(6,(16,32,2,82585)),(7,(32,64,2,82585)),(8,(48,128,3,87350))]:
    U,L,deg,t=target; found=False;x=np.arange(1<<n)
    for pins in combinations(range(n),4):
        idx=sum(((x>>j)&1)<<k for k,j in enumerate(pins))
        shifts=[np.array([rot(int(x),(n-i)%n,n) for x in range(1<<n)]) for i in range(n)]
        for h,r in enumerate(REC):
            if r[0]!=t or h.bit_count()!=8:continue
            g=(h>>idx)&1
            s=sum((g[sh]<<i) for i,sh in enumerate(shifts))
            if np.unique(s).size!=1<<n:continue
            a=list(map(int,s));p=metrics(a)
            if (p['du'],p['L'],p['dmin'],p['invol'])!=(U,L,deg,False):continue
            net=Net(n);o=[net.lut(h,[(j+i)%n for j in pins]) for i in range(n)]
            assert net.evaluate(o)==a and max(net.t[z] for z in o)==t
            key=f'our-small-{n}';print(key,t,hex(h),pins,p,flush=True)
            net.save(D/(key+'-net.json'),o);(D/(key+'-map.json')).write_text(json.dumps(dict(mapping=a,delay_fs=t,properties=p,generator_LUT4=h,pins=pins)))
            found=True;break
        if found:break
    assert found

