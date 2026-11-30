from auditlib import *
import re
for n,stem in [(6,'sbox6_105p952'),(7,'sbox7_rs_du8_109p789'),(8,'rs153_fwd'),(8,'sbox8_rs_du4_nl112_180p538')]:
    path=(ROOT/'03_joint_search/results'/stem/(stem+'.v')) if stem=='rs153_fwd' else D.parents[1]/'additional_runs/paired-lut/v'/(stem+'.v')
    net=Net(n); vals={f'x[{i}]':i for i in range(n)};outs=[None]*n
    for line in path.read_text().splitlines():
        gate=re.match(r'\s*(\w+)_X1\s+\w+\s*\((.*)\);',line)
        if gate:
            op,arg=gate.groups();ports=dict(re.findall(r'\.(\w+)\(([^)]+)\)',arg))
            out=ports.pop('ZN',None) or ports.pop('Z')
            order={'OAI21':['B1','B2','A'],'OAI22':['A1','A2','B1','B2']}.get(op,sorted(ports))
            vals[out]=net.gate(op,*(vals[ports[p]] for p in order))
        a=re.match(r'\s*assign\s+y\[(\d+)\]\s*=\s*(\w+);',line)
        if a:outs[int(a[1])]=vals[a[2]]
    s=net.evaluate(outs);p=metrics(s);t=max(net.t[o] for o in outs)
    exp=bytes.fromhex((D.parents[1]/'hardware/designs'/('lut_'+stem)/'truth.hex').read_text())
    assert list(exp)==s
    key=f'our-{t}';print(key,p)
    (D/(key+'-map.json')).write_text(json.dumps(dict(mapping=s,properties=p,delay_fs=t)));net.save(D/(key+'-net.json'),outs)

