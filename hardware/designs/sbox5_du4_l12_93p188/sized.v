/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:55:34 2026
/////////////////////////////////////////////////////////////


module sbox5_du4_l12_93p188 ( x, y );
  input [4:0] x;
  output [4:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c0_w6, c0_w7, c1_w0, c1_w1,
         c1_w2, c1_w3, c1_w4, c1_w5, c1_w6, c1_w7, c2_w0, c2_w1, c2_w2, c2_w3,
         c2_w4, c2_w5, c2_w6, c2_w7, c3_w0, c3_w1, c3_w2, c3_w3, c3_w4, c3_w5,
         c3_w6, c3_w7, c4_w0, c4_w1, c4_w2, c4_w3, c4_w4, c4_w5, c4_w6, c4_w7,
         c4_w8, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13, n14,
         n15, n16, n17, n18;
  assign y[0] = c0_w7;
  assign y[1] = c1_w7;
  assign y[2] = c2_w7;
  assign y[3] = c3_w7;
  assign y[4] = c4_w8;

  NAND2_X1 g0 ( .A1(n4), .A2(n3), .ZN(c0_w0) );
  NAND2_X1 g2 ( .A1(n18), .A2(x[3]), .ZN(c0_w2) );
  NAND2_X1 g4 ( .A1(x[3]), .A2(n3), .ZN(c0_w4) );
  OAI21_X1 g5 ( .B1(n12), .B2(n14), .A(c0_w4), .ZN(c0_w5) );
  NAND4_X1 g6 ( .A1(n12), .A2(n15), .A3(n4), .A4(x[3]), .ZN(c0_w6) );
  INV_X1 g8 ( .A(n3), .ZN(c1_w0) );
  OAI21_X1 g9 ( .B1(n12), .B2(n18), .A(c1_w0), .ZN(c1_w1) );
  INV_X1 g10 ( .A(x[3]), .ZN(c1_w2) );
  NAND2_X1 g11 ( .A1(n10), .A2(n4), .ZN(c1_w3) );
  OAI21_X1 g13 ( .B1(n15), .B2(x[3]), .A(n18), .ZN(c1_w5) );
  NAND2_X1 g14 ( .A1(n7), .A2(c1_w5), .ZN(c1_w6) );
  OAI22_X1 g16 ( .A1(n11), .A2(n4), .B1(n15), .B2(n18), .ZN(c2_w0) );
  INV_X1 g17 ( .A(n4), .ZN(c2_w1) );
  INV_X1 g18 ( .A(n10), .ZN(c2_w2) );
  INV_X1 g19 ( .A(x[3]), .ZN(c2_w3) );
  OAI21_X1 g20 ( .B1(c2_w1), .B2(c2_w2), .A(c2_w3), .ZN(c2_w4) );
  OAI21_X1 g21 ( .B1(n12), .B2(n15), .A(n3), .ZN(c2_w5) );
  NAND2_X1 g22 ( .A1(n6), .A2(c2_w5), .ZN(c2_w6) );
  NAND2_X1 g24 ( .A1(n11), .A2(x[3]), .ZN(c3_w0) );
  OAI21_X1 g25 ( .B1(n14), .B2(n17), .A(n10), .ZN(c3_w1) );
  NAND2_X1 g26 ( .A1(c3_w0), .A2(c3_w1), .ZN(c3_w2) );
  INV_X1 g27 ( .A(n2), .ZN(c3_w3) );
  NAND2_X1 g28 ( .A1(n4), .A2(n3), .ZN(c3_w4) );
  OAI21_X1 g29 ( .B1(n15), .B2(c3_w3), .A(c3_w4), .ZN(c3_w5) );
  NAND2_X1 g30 ( .A1(n15), .A2(n6), .ZN(c3_w6) );
  INV_X1 g32 ( .A(n3), .ZN(c4_w0) );
  NAND2_X1 g33 ( .A1(n15), .A2(n4), .ZN(c4_w1) );
  OAI21_X1 g34 ( .B1(x[3]), .B2(c4_w0), .A(c4_w1), .ZN(c4_w2) );
  NAND2_X1 g35 ( .A1(n14), .A2(n2), .ZN(c4_w3) );
  NAND2_X1 g36 ( .A1(n4), .A2(x[3]), .ZN(c4_w4) );
  INV_X1 g38 ( .A(n15), .ZN(c4_w6) );
  NAND3_X1 g39 ( .A1(n11), .A2(c4_w6), .A3(n4), .ZN(c4_w7) );
  OAI21_X2 g31 ( .B1(c3_w2), .B2(c3_w5), .A(c3_w6), .ZN(c3_w7) );
  OAI21_X2 g23 ( .B1(c2_w0), .B2(c2_w4), .A(c2_w6), .ZN(c2_w7) );
  OAI21_X2 g12 ( .B1(n15), .B2(c1_w2), .A(c1_w3), .ZN(c1_w4) );
  OAI21_X2 g15 ( .B1(c1_w1), .B2(c1_w4), .A(c1_w6), .ZN(c1_w7) );
  OAI21_X2 g37 ( .B1(n11), .B2(c4_w3), .A(c4_w4), .ZN(c4_w5) );
  OAI21_X2 g40 ( .B1(c4_w2), .B2(c4_w5), .A(c4_w7), .ZN(c4_w8) );
  NAND2_X2 g1 ( .A1(n10), .A2(n8), .ZN(c0_w1) );
  OAI21_X2 g7 ( .B1(c0_w3), .B2(c0_w5), .A(c0_w6), .ZN(c0_w7) );
  OAI21_X2 g3 ( .B1(c0_w0), .B2(c0_w1), .A(c0_w2), .ZN(c0_w3) );
  INV_X2 U1 ( .A(x[4]), .ZN(n1) );
  INV_X1 U2 ( .A(n1), .ZN(n2) );
  INV_X2 U3 ( .A(n1), .ZN(n3) );
  INV_X4 U4 ( .A(n16), .ZN(n4) );
  INV_X1 U5 ( .A(n16), .ZN(n17) );
  INV_X1 U6 ( .A(x[3]), .ZN(n5) );
  INV_X1 U7 ( .A(n5), .ZN(n6) );
  CLKBUF_X1 U8 ( .A(n3), .Z(n7) );
  INV_X1 U9 ( .A(n13), .ZN(n8) );
  INV_X4 U10 ( .A(x[0]), .ZN(n9) );
  INV_X4 U11 ( .A(n9), .ZN(n10) );
  INV_X2 U12 ( .A(n9), .ZN(n11) );
  INV_X2 U13 ( .A(n9), .ZN(n12) );
  INV_X4 U14 ( .A(x[1]), .ZN(n13) );
  INV_X2 U15 ( .A(n13), .ZN(n14) );
  INV_X4 U16 ( .A(n13), .ZN(n15) );
  INV_X4 U17 ( .A(x[2]), .ZN(n16) );
  INV_X2 U18 ( .A(n16), .ZN(n18) );
endmodule

