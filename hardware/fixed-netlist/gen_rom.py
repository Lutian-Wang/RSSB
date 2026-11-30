# Structural ROM for an n-bit S-box. Same organization as the AES ROM:
# nibble predecoders in NAND, NOR2 word lines, NOR/NAND OR-plane per output bit.
import os, re

ROOT = os.path.dirname(os.path.abspath(__file__))
TB = os.path.join(ROOT, '..', 'hw', 'verilog')

JOBS = [
    ('sbox5_du6_84p701', 5),
    ('sbox5_du4_l12_93p188', 5),
    ('sbox5_du4_l16_93p188', 5),
    ('sbox5_ab_110p471', 5),
    ('sbox7_rs_du8_109p789', 7),
    ('sbox8_rs_du4_nl112_180p538', 8),
    ('sbox8_rs_du4_nl112_inverse_182p654', 8),
]


class Net:
    def __init__(self, name, n):
        self.name, self.nbits, self.lines, self.wires, self.k = name, n, [], [], 0

    def w(self):
        self.k += 1
        s = 'n%d' % self.k
        self.wires.append(s)
        return s

    def g(self, cell, out, **pins):
        self.k += 1
        conn = ', '.join('.%s(%s)' % (a, b) for a, b in pins.items())
        self.lines.append('  %s U%d (%s, .%s(%s));' % (cell, self.k, conn, out[0], out[1]))

    def dump(self):
        n = self.nbits
        s = ['module %s (x, y);' % self.name,
             '  input [%d:0] x;' % (n - 1),
             '  output [%d:0] y;' % (n - 1)]
        for i in range(0, len(self.wires), 12):
            s.append('  wire ' + ', '.join(self.wires[i:i + 12]) + ';')
        s += self.lines + ['endmodule', '']
        return '\n'.join(s)


def load_table(name, n):
    txt = open(os.path.join(TB, 'tb_%s.v' % name), encoding='utf-8').read()
    exp = {}
    for i, v in re.findall(r'exp\[(\d+)\]\s*=\s*\d+\'d(\d+)', txt):
        exp[int(i)] = int(v)
    if len(exp) != 1 << n:
        raise SystemExit('%s has %d entries' % (name, len(exp)))
    return [exp[i] for i in range(1 << n)]


def inv(net, a):
    o = net.w()
    net.g('INV_X1', ('ZN', o), A=a)
    return o


def or_tree(net, sig):
    """OR of active-high signals. Returns (net_name, is_inverted)."""
    inverted = False
    while len(sig) > 1:
        nxt = []
        for i in range(0, len(sig), 4):
            grp = sig[i:i + 4]
            if len(grp) == 1:
                nxt.append(inv(net, grp[0]))
                continue
            o = net.w()
            kind = 'NAND' if inverted else 'NOR'
            pins = {'A%d' % (j + 1): grp[j] for j in range(len(grp))}
            net.g('%s%d_X1' % (kind, len(grp)), ('ZN', o), **pins)
            nxt.append(o)
        sig, inverted = nxt, not inverted
    return sig[0], inverted


def drive_y(net, k, node, inverted):
    y = 'y[%d]' % k
    if inverted:
        net.g('INV_X1', ('ZN', y), A=node)
    else:
        net.lines.append('  assign %s = %s;' % (y, node))


def predecode(net, lit, base, width):
    dec = []
    cell = 'NAND%d_X1' % width
    for v in range(1 << width):
        o = net.w()
        pins = {'A%d' % (j + 1): lit(base + j, (v >> j) & 1) for j in range(width)}
        net.g(cell, ('ZN', o), **pins)
        dec.append(o)
    return dec


def gen(name, n, table):
    net = Net('lut_' + name, n)
    xn = [inv(net, 'x[%d]' % i) for i in range(n)]

    def lit(i, b):
        return ('x[%d]' % i) if b else xn[i]

    if n == 5:
        low = predecode(net, lit, 0, 4)
        word = []
        for a in range(32):
            o = net.w()
            hi = xn[4] if (a >> 4) & 1 else 'x[4]'
            net.g('NOR2_X1', ('ZN', o), A1=low[a & 15], A2=hi)
            word.append(o)
    elif n == 7:
        lo = predecode(net, lit, 0, 3)
        hi = predecode(net, lit, 3, 4)
        word = []
        for a in range(128):
            o = net.w()
            net.g('NOR2_X1', ('ZN', o), A1=lo[a & 7], A2=hi[a >> 3])
            word.append(o)
    elif n == 8:
        p0 = predecode(net, lit, 0, 4)
        p1 = predecode(net, lit, 4, 4)
        word = []
        for a in range(256):
            o = net.w()
            net.g('NOR2_X1', ('ZN', o), A1=p0[a & 15], A2=p1[a >> 4])
            word.append(o)
    else:
        raise SystemExit(n)
    for k in range(n):
        terms = [word[a] for a in range(1 << n) if (table[a] >> k) & 1]
        if not terms:
            net.g('NOR2_X1', ('ZN', 'y[%d]' % k), A1='x[0]', A2=xn[0])
            continue
        node, inverted = or_tree(net, terms)
        drive_y(net, k, node, inverted)
    return net


def main():
    os.makedirs(os.path.join(ROOT, 'v'), exist_ok=True)
    for name, n in JOBS:
        table = load_table(name, n)
        net = gen(name, n, table)
        path = os.path.join(ROOT, 'v', net.name + '.v')
        open(path, 'w', encoding='utf-8', newline='\n').write(net.dump())
        print(net.name, 'cells', len(net.lines), 'entries', len(table))


if __name__ == '__main__':
    main()
