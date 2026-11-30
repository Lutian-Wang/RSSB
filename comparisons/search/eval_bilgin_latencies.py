"""
Exact evaluation of the S-boxes and domain-extension circuits of:
  - Bilgin et al., "Low AND Depth and Efficient Inverses: a Guide on S-boxes for Low-latency Masking", ToSC 2020(1):144-184
  - Tian, Liu, and Zeng, "A further study on bridge structures and constructing bijective S-boxes for low-latency masking", DCC 91(11):3709-3739, 2023
under the NanGate 45-nm Open Cell Library delay model (Table 3, rules M1-M5).
"""
import heapq

D_INV   = 22.048
D_NAND2 = 27.886
D_OAI21 = 32.651
D_NAND3 = 34.767
D_AND2  = 40.171
D_NOR2  = 40.650
D_NAND4 = 44.487
D_OAI22 = 54.596
D_XNOR2 = 57.604
D_XOR2  = 73.019

def eval_subcircuit_arr(m, stmts, in_arr):
    arr = {f"x{i}": in_arr[i] for i in range(m)}
    for lhs, op, args in stmts:
        if op == "MOV":
            arr[lhs] = arr[args[0]]
        elif op == "NOT":
            arr[lhs] = arr[args[0]] + D_INV
        elif op == "AND":
            h = [arr[a] for a in args]
            heapq.heapify(h)
            while len(h) > 1:
                u = heapq.heappop(h)
                v = heapq.heappop(h)
                heapq.heappush(h, max(u, v) + D_AND2)
            arr[lhs] = h[0]
        elif op == "XOR":
            h = [arr[a] for a in args]
            heapq.heapify(h)
            while len(h) > 1:
                u = heapq.heappop(h)
                v = heapq.heappop(h)
                heapq.heappush(h, max(u, v) + D_XOR2)
            arr[lhs] = h[0]
    return [arr[f"y{i}"] for i in range(m)]

def parse_stmts(text):
    stmts = []
    for raw in text.replace("\n", ";").split(";"):
        line = raw.strip().lstrip("·").strip()
        if not line:
            continue
        lhs, rhs = [s.strip() for s in line.split("=")]
        if "⊕" in rhs:
            parts = [p.strip() for p in rhs.split("⊕")]
            args = []
            for p in parts:
                if p.startswith("∼"):
                    v = p[1:].strip()
                    tmp = f"_not_{v}_{len(stmts)}"
                    stmts.append((tmp, "NOT", [v]))
                    args.append(tmp)
                else:
                    args.append(p)
            stmts.append((lhs, "XOR", args))
        elif "·" in rhs:
            parts = [p.strip() for p in rhs.split("·")]
            args = []
            for p in parts:
                if p.startswith("∼"):
                    v = p[1:].strip()
                    tmp = f"_not_{v}_{len(stmts)}"
                    stmts.append((tmp, "NOT", [v]))
                    args.append(tmp)
                else:
                    args.append(p)
            stmts.append((lhs, "AND", args))
        elif rhs.startswith("∼"):
            v = rhs[1:].strip()
            stmts.append((lhs, "NOT", [v]))
        else:
            stmts.append((lhs, "MOV", [rhs]))
    return stmts

# Circuits from Appendix of Bilgin et al. (ToSC 2020, pp. 173-184)
c_3bit_x3 = "p0 = x0 · x2; p1 = x0 · x1; p2 = x1 · x2; l0 = x0 ⊕ x1; l1 = l0 ⊕ x2; y0 = l1 ⊕ p2; l2 = x1 ⊕ p0; y1 = l2 ⊕ p1; y2 = x2 ⊕ p1;"
c_3bit_x6 = "p0 = x0 · x2; p1 = x0 · x1; p2 = x1 · x2; l1 = x1 ⊕ x2; l0 = x0 ⊕ l1; y0 = l0 ⊕ p2; y1 = x2 ⊕ p1; y2 = l1 ⊕ p0;"
c_4bit_ic13 = "t0 = x1 · x2; t1 = x0 · x2; l2 = t0 ⊕ t1; l3 = x3 ⊕ t1; n1 = x0 ⊕ t0; t3 = x3 · n1; n3 = x2 ⊕ t0; l4 = x1 ⊕ l2; t4 = l3 · x1; y2 = x3 ⊕ l2; y0 = l4 ⊕ t3; y3 = n3 ⊕ t4; y1 = n1;"
c_4bit_x3 = "q3 = x0 ⊕ x3; q1 = x1 ⊕ x3; l0 = x0 ⊕ x2; l1 = l0 ⊕ q1; l2 = l0 ⊕ x1; q0 = ∼x2; t0 = q0 · q1; q2 = ∼l0; t1 = q2 · q3; q5 = ∼x0; t2 = l2 · q5; q7 = q3 ⊕ x2; t3 = l1 · q7; y0 = x0 ⊕ t2; y1 = l2 ⊕ t1 ⊕ t3; y2 = x1 ⊕ x2 ⊕ t0 ⊕ t3; y3 = x0 ⊕ x1 ⊕ t2 ⊕ t3;"
c_4bit_x6 = "q3 = x0 ⊕ x1; q5 = x2 ⊕ x3; l0 = q3 ⊕ q5; q7 = x1 ⊕ x2; l2 = q3 ⊕ x3; l3 = ∼x0; q1 = x0 ⊕ q5; t0 = l0 · q1; q2 = ∼l2; t1 = q2 · q3; q4 = l3 ⊕ x3; t2 = q4 · q5; t3 = l3 · q7; y0 = x0 ⊕ t3; y1 = x1 ⊕ t1 ⊕ t2; y2 = l2 ⊕ t0 ⊕ t2; y3 = x3 ⊕ t2 ⊕ t3;"
c_5bit_fides = "n0 = ∼x2; n1 = ∼x4; q1 = x1 ⊕ n1; q2 = x3 ⊕ q1; q0 = n0 ⊕ q2; t0 = q0 · q1; n3 = x0 ⊕ x2; n2 = ∼n3; l2 = ∼q1; q3 = l2 ⊕ n2; t1 = q2 · q3; l0 = x1 ⊕ x2; q4 = l0; l1 = x1 ⊕ x3; q5 = l1 ⊕ n3; t2 = q4 · q5; q6 = x3 ⊕ n1; q7 = x1 ⊕ n3; t3 = q6 · q7; q8 = x4 ⊕ n3; q9 = x4; t4 = q8 · q9; q10 = x2; q11 = n2 ⊕ q2; t5 = q10 · q11; q12 = n0 ⊕ q6; n7 = ∼l1; q13 = x0 ⊕ n7; t6 = q12 · q13; m1 = t4 ⊕ t6; m2 = t1 ⊕ t2; m3 = t0 ⊕ t2; m4 = t3 ⊕ t5; m5 = t0 ⊕ t6; m6 = m1 ⊕ t3; y0 = l0 ⊕ t0 ⊕ m1; y1 = l2 ⊕ m4 ⊕ m5; y2 = l1 ⊕ m3 ⊕ m6; y3 = x1 ⊕ m6; y4 = x3 ⊕ m2 ⊕ m6;"
c_5bit_x3 = "q1 = x0 ⊕ x3; q0 = q1 ⊕ x2; q3 = x2 ⊕ x4; q5 = x0 ⊕ q3; q9 = q3 ⊕ x3; q7 = x0 ⊕ x1; q8 = x0 ⊕ x2; l0 = q7 ⊕ q3; l2 = x1 ⊕ x4; l3 = x2 ⊕ x3; l4 = x1 ⊕ x2; t0 = q0 · q1; q2 = ∼x3 ⊕ x4; t1 = q2 · q3; q4 = ∼l2; t2 = q4 · q5; q6 = ∼q9; t3 = q6 · q7; t4 = q8 · q9; q10 = ∼x0 ⊕ x4; t5 = q10 · l0; q13 = ∼x1; t6 = x3 · q13; l6 = t0 ⊕ t5; l7 = t2 ⊕ t6; y0 = l4 ⊕ x3 ⊕ l6 ⊕ t3; y1 = l3 ⊕ t2 ⊕ t5; y2 = l4 ⊕ t0 ⊕ t1 ⊕ l7 ⊕ t3 ⊕ t4; y3 = l3 ⊕ l6 ⊕ t1; y4 = l2 ⊕ l6 ⊕ l7;"
c_5bit_x5 = "l0 = x0 ⊕ x3; l1 = x2 ⊕ x3; l2 = x0 ⊕ x4; l3 = x1 ⊕ x2; l4 = l2 ⊕ l3; l5 = l2 ⊕ x2; l6 = x1 ⊕ x4; l7 = l1 ⊕ l6; q0 = x0 ⊕ l3; t0 = q0 · l4; q2 = ∼l2 ⊕ x3; q3 = ∼x3; t1 = q2 · q3; q5 = ∼l1; t2 = x1 · q5; q6 = ∼x4; t3 = q6 · q3; q8 = ∼l5; q9 = ∼l0; t4 = q8 · q9; q10 = ∼l2 ⊕ x1; q11 = ∼l7; t5 = q10 · q11; q12 = l6 ⊕ x3; t6 = q12 · l5; l9 = t2 ⊕ t5; y0 = l2 ⊕ t0 ⊕ t6; y1 = x2 ⊕ t3 ⊕ t5; y2 = l0 ⊕ t0 ⊕ l9 ⊕ t3; y3 = l6 ⊕ l9 ⊕ t4 ⊕ t6; y4 = l6 ⊕ x3 ⊕ t1 ⊕ l9;"
c_6bit_q2258 = "l0 = x0 ⊕ x4; l1 = x2 ⊕ x5; l2 = x3 ⊕ x5; q4 = ∼l0; q7 = ∼l1; q8 = ∼l2; l3 = x1 ⊕ x5; l4 = l3 ⊕ x2; l5 = l1 ⊕ x4; l6 = x2 ⊕ x3; l7 = x1 ⊕ x2; l8 = l6 ⊕ x5; q0 = ∼l4; q1 = ∼l5; t0 = q0 · q1; q3 = q4 ⊕ l6; t1 = q1 · q3; t2 = q4 · q0; q6 = q4 ⊕ x2; t3 = q6 · q7; q9 = ∼l7 ⊕ x4; t4 = q8 · q9; q10 = x0 ⊕ l7; q11 = l6 ⊕ x4; t5 = q10 · q11; q12 = l7 ⊕ x3; q13 = ∼l0 ⊕ x5; t6 = q12 · q13; q14 = ∼x1; q15 = l8; t7 = q14 · q15; l10 = t1 ⊕ t2; l11 = t6 ⊕ t7; l12 = t5 ⊕ t7; y0 = l2 ⊕ l10 ⊕ l11; y1 = x0 ⊕ l8 ⊕ t0 ⊕ t1 ⊕ l12 ⊕ t6; y2 = x0 ⊕ x1 ⊕ l8 ⊕ l12; y3 = l3 ⊕ t1 ⊕ t3 ⊕ l11; y4 = x1 ⊕ x4 ⊕ t2 ⊕ t4 ⊕ t5 ⊕ t6; y5 = l10 ⊕ l12;"
c_6bit_q2263 = "l0 = x1 ⊕ x5; l1 = x0 ⊕ x1; l2 = x2 ⊕ x4; q3 = ∼l0; q7 = ∼l1; q12 = ∼l2; l3 = l1 ⊕ x4; l4 = x3 ⊕ x5; l5 = l2 ⊕ x3; l6 = x2 ⊕ x5; l7 = l6 ⊕ l1; l8 = x0 ⊕ x4; q0 = x0 ⊕ l2 ⊕ l4; t0 = q0 · l7; q2 = q7 ⊕ x3; t1 = q2 · q3; q4 = ∼l3; q5 = ∼x3; t2 = q4 · q5; q6 = ∼l8 ⊕ l4; t3 = q6 · q7; q8 = ∼x1 ⊕ l2; q9 = l3 ⊕ l4; t4 = q8 · q9; q10 = ∼l4 ⊕ x4; q11 = ∼x1 ⊕ l5; t5 = q10 · q11; q13 = ∼x5; t6 = q12 · q13; q14 = l5; q15 = q7 ⊕ l4; t7 = q14 · q15; l10 = t2 ⊕ t3; l11 = t4 ⊕ t7; l12 = t5 ⊕ t6; y0 = l8 ⊕ x5 ⊕ t2 ⊕ t5 ⊕ t7; y1 = x5 ⊕ l10; y2 = x1 ⊕ x2 ⊕ t0 ⊕ t1 ⊕ t6 ⊕ l11; y3 = l3 ⊕ l10 ⊕ l11; y4 = l4 ⊕ t1 ⊕ t2 ⊕ l12; y5 = l7 ⊕ x3 ⊕ l12;"
c_7bit_x3 = "q18 = x0 ⊕ x6; l0 = x1 ⊕ x4; l1 = x1 ⊕ x3; l2 = x0 ⊕ x1; l3 = x1 ⊕ x5; l4 = x0 ⊕ x3; q0 = ∼l0; q1 = ∼l1; q7 = ∼l2; q8 = ∼l3; q19 = ∼l4; l5 = x2 ⊕ x3; l6 = x4 ⊕ x6; l7 = l5 ⊕ l6; l8 = l6 ⊕ x5; l9 = x5 ⊕ x6; l10 = x4 ⊕ x5; l11 = l8 ⊕ x2; l12 = x0 ⊕ x4; l13 = l12 ⊕ l5; l14 = l2 ⊕ l5; l15 = l5 ⊕ l9; t0 = q0 · q1; q2 = x1 ⊕ l11; q3 = ∼q18 ⊕ l1; t1 = q2 · q3; q4 = l0 ⊕ l5; q5 = x0 ⊕ l15; t2 = q4 · q5; q6 = q7 ⊕ x4; t3 = q6 · q7; q9 = l13; t4 = q8 · q9; q10 = ∼x0; q11 = l0 ⊕ x2; t5 = q10 · q11; q12 = x0 ⊕ l10; q13 = l2 ⊕ x5; t6 = q12 · q13; q14 = l14 ⊕ l6; q15 = x0 ⊕ l8; t7 = q14 · q15; q16 = ∼l7; q17 = ∼x0 ⊕ x2 ⊕ l10; t8 = q16 · q17; t9 = q18 · q19; q20 = x0 ⊕ l15; q21 = ∼x3; t10 = q20 · q21; q22 = q7 ⊕ x2 ⊕ l6; q23 = ∼l4 ⊕ l9; t11 = q22 · q23; q24 = x1 ⊕ l10; q25 = l4 ⊕ x5; t12 = q24 · q25; q26 = l2 ⊕ x3 ⊕ x5; q27 = ∼x1 ⊕ l5 ⊕ x6; t13 = q26 · q27; q28 = ∼l12 ⊕ x2; q29 = q7 ⊕ x6; t14 = q28 · q29; l16 = t1 ⊕ t3; l17 = l16 ⊕ t6; l18 = t9 ⊕ t10; l19 = t13 ⊕ t14; y0 = x1 ⊕ l15 ⊕ l17 ⊕ t8; y1 = x0 ⊕ l11 ⊕ t0 ⊕ t3 ⊕ t5 ⊕ t8 ⊕ t10 ⊕ l19; y2 = l2 ⊕ l11 ⊕ t2 ⊕ l16 ⊕ t8 ⊕ t12; y3 = l14 ⊕ l9 ⊕ t0 ⊕ t2 ⊕ t6 ⊕ l18 ⊕ t14; y4 = l13 ⊕ t2 ⊕ t4 ⊕ l18 ⊕ t13; y5 = l7 ⊕ t5 ⊕ l17 ⊕ t7 ⊕ t9 ⊕ t11 ⊕ t12; y6 = x3 ⊕ l9 ⊕ t6 ⊕ t11 ⊕ l19;"

if __name__ == "__main__":
    for name, m, code in [
        ("5-bit x^5", 5, c_5bit_x5),
        ("5-bit x^3", 5, c_5bit_x3),
        ("5-bit Fides", 5, c_5bit_fides),
        ("6-bit Q2258", 6, c_6bit_q2258),
        ("6-bit Q2263", 6, c_6bit_q2263),
        ("7-bit x^3", 7, c_7bit_x3),
    ]:
        arr = eval_subcircuit_arr(m, parse_stmts(code), [0.0]*m)
        print(f"{name:20s}: {max(arr):.3f} ps")
