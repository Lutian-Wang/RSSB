"""Read structural model circuits, evaluate every input, and trace fixed gate delays."""
import json
from functools import lru_cache
import re
import sys
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'comparisons'))
from verify import DELAY, evaluate, properties

def graph(path, width):
    if path.suffix=='.json':
        data=json.loads(path.read_text())
        assert width==data['inputs']
        return data
    text=re.sub(r'//[^\n]*','',path.read_text())
    aliases=dict(re.findall(r'\bassign\s+(\S+)\s*=\s*(\S+?)\s*;',text))
    cells={}
    pattern=r'\b(\w+)_X\d+\s+\w+\s*\((.*?)\);'
    for match in re.finditer(pattern,text,re.S):
        kind,body=match.groups()
        pins=dict(re.findall(r'\.(\w+)\s*\(\s*([^\s)]+)\s*\)',body))
        output=pins.pop('ZN',None) or pins.pop('Z')
        assert kind in DELAY and output not in cells
        order={'OAI21':['B1','B2','A'],'OAI22':['A1','A2','B1','B2']}.get(kind,sorted(pins))
        cells[output]=(kind,[pins[k] for k in order])
    gates=[]
    @lru_cache(None)
    def wire(name):
        if name in aliases:
            return wire(aliases[name])
        m=re.fullmatch(r'x\[(\d+)\]',name)
        if m:
            assert int(m[1])<width
            return int(m[1])
        kind,children=cells[name]
        args=[wire(x) for x in children]
        gates.append([kind,*args])
        return width+len(gates)-1
    outputs=[wire(f'y[{j}]') for j in range(width)]
    for name in cells:wire(name)
    assert len(gates)==len(cells)
    return dict(inputs=width,gates=gates,outputs=outputs)

def check_path(data,expected):
    """Check that this gate sequence is an actual maximum path, including ties."""
    n=data['inputs']
    times=[0]*n
    parents=[[] for _ in range(n)]
    for gate,*inputs in data['gates']:
        longest=max(times[j] for j in inputs)
        parents.append([j for j in inputs if times[j]==longest])
        times.append(longest+DELAY[gate])
    worst=max(times[j] for j in data['outputs'])
    @lru_cache(None)
    def matches(node,level):
        if node<n:return level==-1
        return (level>=0 and data['gates'][node-n][0]==expected[level]
                and any(matches(j,level-1) for j in parents[node]))
    return any(times[j]==worst and matches(j,len(expected)-1) for j in data['outputs'])

def inverse(table):
    result=[0]*len(table)
    for x,y in enumerate(table):result[y]=x
    return result

def rotation_step(table,n):
    def shift(x,k):return ((x<<k)|(x>>(n-k)))&((1<<n)-1)
    return next(k for k in range(1,n+1) if n%k==0 and all(table[shift(x,k)]==shift(y,k) for x,y in enumerate(table)))
