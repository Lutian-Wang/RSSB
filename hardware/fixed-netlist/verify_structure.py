"""Compare the logic feeding each output, ignoring drive strength and transparent buffering."""
from collections import Counter
from functools import lru_cache
import hashlib
import json
from pathlib import Path
import re

ROOT=Path(__file__).resolve().parent
cell_re=re.compile(r'^\s*(\w+)_X\d+\s+(\w+)\s*\((.*?)\);',re.M|re.S)
pin_re=re.compile(r'\.(\w+)\s*\(\s*([^\s)]+)\s*\)')

def circuit(path):
    text=path.read_text()
    drivers={}
    instances={}
    hist=Counter()
    for kind,instance,pinlist in cell_re.findall(text):
        pins=dict(pin_re.findall(pinlist))
        dest=pins.pop('ZN',None) or pins.pop('Z',None)
        assert instance not in instances
        instances[instance]=kind
        hist[kind]+=1
        if dest is not None:
            assert dest not in drivers
            drivers[dest]=kind,pins
    for dest,src in re.findall(r'assign\s+(\S+)\s*=\s*([^\s;]+)\s*;',text):
        assert dest not in drivers
        drivers[dest]='ASSIGN',{'A':src}
    @lru_cache(None)
    def trace(wire):
        if re.fullmatch(r'x\[\d+\]',wire):
            return wire,False
        kind,pins=drivers[wire]
        inputs={key:trace(value) for key,value in pins.items()}
        if kind in ('ASSIGN','CLKBUF','BUF','INV'):
            child,neg=next(iter(inputs.values()))
            return child,neg^(kind=='INV')
        if kind=='OAI21':
            args=(inputs['A'],tuple(sorted((inputs['B1'],inputs['B2']))))
        elif kind=='OAI22':
            args=tuple(sorted([tuple(sorted((inputs['A1'],inputs['A2']))),tuple(sorted((inputs['B1'],inputs['B2'])))]))
        elif re.fullmatch(r'(NAND|NOR|AND|OR)[234]',kind):
            args=tuple(sorted(inputs.values()))
        else:
            raise ValueError(kind)
        return hashlib.sha256(repr((kind,args)).encode()).hexdigest(),False
    return [trace(f'y[{i}]') for i in range(8)],instances,hist

def check(row):
    design=row['design']
    before,old,old_hist=circuit(ROOT/'v'/(design+'.v'))
    after,new,new_hist=circuit(ROOT/'results'/row['tag']/'mapped.v')
    changed={key:[v,new.get(key)] for key,v in old.items() if v!=new.get(key)}
    added=Counter(v for key,v in new.items() if key not in old)
    return dict(design=design,outputs_with_same_gate_tree=sum(a==b for a,b in zip(before,after)),
                outputs_checked=len(before),input_cells=dict(old_hist),output_cells=dict(new_hist),
                added_cell_types=dict(added),original_instances_with_changed_type_or_missing=changed)

if __name__=='__main__':
    rows=[check(row) for row in json.loads((ROOT/'chosen.json').read_text())]
    (ROOT/'structure.json').write_text(json.dumps(rows,indent=2)+'\n')
    for row in rows:
        print(row['design'],row['outputs_with_same_gate_tree'],'/ 8 trees,',
              len(row['original_instances_with_changed_type_or_missing']),'original cells changed,',
              row['added_cell_types'])
        assert row['outputs_with_same_gate_tree']==8
