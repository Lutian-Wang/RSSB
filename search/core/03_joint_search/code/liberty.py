"""Minimal Liberty (NLDM) reader and load-aware static timing for small netlists.

Only what is needed here: per-cell pin capacitances and the cell_rise/cell_fall/
rise_transition/fall_transition tables of each timing arc (2-D, index_1 =
input transition, index_2 = output load), with bilinear interpolation /
extrapolation as in standard NLDM STA.
"""
import re, numpy as np

def _tokenize_groups(text):
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    text = text.replace('\\\n', ' ')
    return text

class Table:
    def __init__(self, i1, i2, v):
        self.i1 = np.array(i1); self.i2 = np.array(i2); self.v = np.array(v).reshape(len(i1), len(i2))
    def __call__(self, slew, load):
        def seg(ax, x):
            j = np.searchsorted(ax, x) - 1
            j = min(max(j, 0), len(ax) - 2)
            return j, (x - ax[j]) / (ax[j+1] - ax[j])
        a, ta = seg(self.i1, slew); b, tb = seg(self.i2, load)
        v = self.v
        return ((1-ta)*(1-tb)*v[a,b] + ta*(1-tb)*v[a+1,b] + (1-ta)*tb*v[a,b+1] + ta*tb*v[a+1,b+1])

def parse(path, cells):
    txt = _tokenize_groups(open(path).read())
    # templates
    tmpl = {}
    for m in re.finditer(r'lu_table_template\s*\(\s*(\w+)\s*\)\s*\{(.*?)\}', txt, flags=re.S):
        body = m.group(2)
        i1 = re.search(r'index_1\s*\(\s*"([^"]*)"', body); i2 = re.search(r'index_2\s*\(\s*"([^"]*)"', body)
        tmpl[m.group(1)] = ([float(x) for x in i1.group(1).split(',')] if i1 else None,
                            [float(x) for x in i2.group(1).split(',')] if i2 else None)
    lib = {}
    for name in cells:
        start = txt.find(f'cell ({name})')
        if start < 0: start = txt.find(f'cell("{name}")')
        assert start >= 0, name
        # find matching brace
        i = txt.index('{', start); depth = 0; j = i
        while True:
            if txt[j] == '{': depth += 1
            elif txt[j] == '}':
                depth -= 1
                if depth == 0: break
            j += 1
        body = txt[i+1:j]
        cell = {'cap': {}, 'arcs': {}, 'area': float(re.search(r'area\s*:\s*([\d.]+)', body).group(1))}
        # pins
        for pm in re.finditer(r'pin\s*\(\s*"?(\w+)"?\s*\)\s*\{', body):
            k = pm.end(); depth = 1; q = k
            while depth:
                if body[q] == '{': depth += 1
                elif body[q] == '}': depth -= 1
                q += 1
            pb = body[k:q-1]; pin = pm.group(1)
            if re.search(r'direction\s*:\s*input', pb):
                cell['cap'][pin] = float(re.search(r'\bcapacitance\s*:\s*([\d.]+)', pb).group(1))
            else:
                for tm in re.finditer(r'timing\s*\(\s*\)\s*\{', pb):
                    k2 = tm.end(); depth = 1; q2 = k2
                    while depth:
                        if pb[q2] == '{': depth += 1
                        elif pb[q2] == '}': depth -= 1
                        q2 += 1
                    tb = pb[k2:q2-1]
                    rp = re.search(r'related_pin\s*:\s*"(\w+)"', tb).group(1)
                    sense = re.search(r'timing_sense\s*:\s*(\w+)', tb).group(1)
                    arc = {'sense': sense}
                    for key in ('cell_rise','cell_fall','rise_transition','fall_transition'):
                        mm = re.search(key + r'\s*\(\s*(\w+)\s*\)\s*\{(.*?)\}', tb, flags=re.S)
                        tn = mm.group(1); b2 = mm.group(2)
                        i1 = re.search(r'index_1\s*\(\s*"([^"]*)"', b2); i2 = re.search(r'index_2\s*\(\s*"([^"]*)"', b2)
                        i1 = [float(x) for x in i1.group(1).split(',')] if i1 else tmpl[tn][0]
                        i2 = [float(x) for x in i2.group(1).split(',')] if i2 else tmpl[tn][1]
                        vals = re.search(r'values\s*\((.*?)\)\s*;', b2, flags=re.S).group(1)
                        vals = [float(x) for x in re.findall(r'[-\d.eE+]+', vals)]
                        arc[key] = Table(i1, i2, vals)
                    cell['arcs'][rp] = arc
                cell['out'] = pin
        lib[name] = cell
    return lib
