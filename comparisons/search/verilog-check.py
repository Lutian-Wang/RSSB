from auditlib import *
import re
V=D.parents[1]/'additional_runs/reference-polarities/fixed/v'
for key,path in [('jia',V/'jcf26.v'),('our-invol',ROOT/'03_joint_search/results/rs176_invol/rs176_invol.v')]:
    net=Net(8);signals={f'x[{i}]':i for i in range(8)};outs=[None]*8
    for line in path.read_text().splitlines():
        g=re.match(r'\s*(\w+)_X1\s+\w+\s*\((.*)\);',line)
        if g:
            name,gargs=g.groups();ports=dict(re.findall(r'\.(\w+)\(([^)]+)\)',gargs))
            dest=ports.pop('ZN',None) or ports.pop('Z')
            order={'OAI21':['B1','B2','A'],'OAI22':['A1','A2','B1','B2']}.get(name,sorted(ports))
            signals[dest]=net.gate(name,*(signals[ports[p]] for p in order))
        a=re.match(r'\s*assign\s+y\[(\d+)\]\s*=\s*(\w+);',line)
        if a:outs[int(a[1])]=signals[a[2]]
    S=net.evaluate(outs);time=max(net.t[o] for o in outs)
    if key=='jia':
        expected=list(map(int,re.findall(r"exp\[\d+\] = \d+'d(\d+)",(V/'tb_jcf26.v').read_text())))
    else:
        expected=[int(x,16) for l in (path.parent/'sbox.txt').read_text().splitlines() if not l.startswith('#') for x in l.split()]
    assert S==expected;print(key,time,metrics(S))
    net.save(D/(key+'-net.json'),outs);(D/(key+'-map.json')).write_text(json.dumps(dict(mapping=S,properties=metrics(S),delay_fs=time)))

