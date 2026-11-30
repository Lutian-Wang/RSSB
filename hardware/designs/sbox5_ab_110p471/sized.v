/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:55:42 2026
/////////////////////////////////////////////////////////////


module sbox5_ab_110p471 ( x, y );
  input [4:0] x;
  output [4:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c0_w6, c0_w7, c0_w8, c0_w9,
         c0_w10, c1_w0, c1_w1, c1_w2, c1_w3, c1_w4, c1_w5, c1_w6, c1_w7, c1_w8,
         c1_w9, c2_w0, c2_w1, c2_w2, c2_w3, c2_w4, c2_w5, c2_w6, c2_w7, c2_w8,
         c2_w9, c3_w0, c3_w1, c3_w2, c3_w3, c3_w4, c3_w5, c3_w6, c3_w7, c3_w8,
         c4_w0, c4_w1, c4_w2, c4_w3, c4_w4, c4_w5, c4_w6, c4_w7, c4_w8, c4_w9,
         n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13;
  assign y[0] = c0_w10;
  assign y[1] = c1_w9;
  assign y[2] = c2_w9;
  assign y[3] = c3_w8;
  assign y[4] = c4_w9;

  NOR2_X1 g0 ( .A1(n1), .A2(n4), .ZN(c0_w0) );
  NAND2_X1 g1 ( .A1(n13), .A2(n9), .ZN(c0_w1) );
  INV_X1 g2 ( .A(c0_w1), .ZN(c0_w2) );
  INV_X1 g3 ( .A(n6), .ZN(c0_w3) );
  NAND2_X1 g4 ( .A1(n7), .A2(c0_w3), .ZN(c0_w4) );
  OAI21_X1 g5 ( .B1(c0_w0), .B2(c0_w2), .A(c0_w4), .ZN(c0_w5) );
  OAI22_X1 g6 ( .A1(n6), .A2(n13), .B1(n6), .B2(n9), .ZN(c0_w6) );
  OAI21_X1 g7 ( .B1(n11), .B2(n13), .A(n7), .ZN(c0_w7) );
  INV_X1 g8 ( .A(c0_w7), .ZN(c0_w8) );
  NAND2_X1 g9 ( .A1(c0_w6), .A2(c0_w8), .ZN(c0_w9) );
  NAND2_X1 g10 ( .A1(c0_w5), .A2(c0_w9), .ZN(c0_w10) );
  NAND2_X1 g11 ( .A1(n7), .A2(n6), .ZN(c1_w0) );
  INV_X1 g12 ( .A(c1_w0), .ZN(c1_w1) );
  OAI22_X1 g13 ( .A1(n11), .A2(n9), .B1(n6), .B2(n13), .ZN(c1_w2) );
  INV_X1 g14 ( .A(n13), .ZN(c1_w3) );
  INV_X1 g15 ( .A(n11), .ZN(c1_w4) );
  OAI21_X1 g16 ( .B1(n6), .B2(c1_w3), .A(c1_w4), .ZN(c1_w5) );
  INV_X1 g17 ( .A(n6), .ZN(c1_w6) );
  INV_X1 g18 ( .A(n9), .ZN(c1_w7) );
  OAI21_X1 g19 ( .B1(n7), .B2(c1_w6), .A(c1_w7), .ZN(c1_w8) );
  NAND2_X1 g21 ( .A1(n1), .A2(n3), .ZN(c2_w0) );
  INV_X1 g22 ( .A(c2_w0), .ZN(c2_w1) );
  OAI22_X1 g23 ( .A1(n7), .A2(n4), .B1(n11), .B2(n6), .ZN(c2_w2) );
  INV_X1 g24 ( .A(n11), .ZN(c2_w3) );
  INV_X1 g25 ( .A(n7), .ZN(c2_w4) );
  OAI21_X1 g26 ( .B1(n9), .B2(c2_w3), .A(c2_w4), .ZN(c2_w5) );
  INV_X1 g27 ( .A(n6), .ZN(c2_w6) );
  OAI21_X1 g29 ( .B1(n11), .B2(c2_w6), .A(c2_w7), .ZN(c2_w8) );
  NOR2_X1 g31 ( .A1(n7), .A2(n1), .ZN(c3_w0) );
  NAND2_X1 g32 ( .A1(n6), .A2(n9), .ZN(c3_w1) );
  NAND2_X1 g33 ( .A1(n7), .A2(n4), .ZN(c3_w2) );
  NAND2_X1 g34 ( .A1(c3_w1), .A2(c3_w2), .ZN(c3_w3) );
  INV_X1 g35 ( .A(n7), .ZN(c3_w4) );
  OAI21_X1 g36 ( .B1(n4), .B2(c3_w4), .A(n9), .ZN(c3_w5) );
  INV_X1 g37 ( .A(n11), .ZN(c3_w6) );
  OAI21_X1 g38 ( .B1(n7), .B2(c3_w6), .A(n6), .ZN(c3_w7) );
  NAND2_X1 g44 ( .A1(n7), .A2(n9), .ZN(c4_w4) );
  NAND2_X1 g45 ( .A1(c4_w3), .A2(c4_w4), .ZN(c4_w5) );
  INV_X1 g46 ( .A(c4_w5), .ZN(c4_w6) );
  INV_X1 g47 ( .A(n9), .ZN(c4_w7) );
  NAND3_X1 g48 ( .A1(n6), .A2(c4_w7), .A3(c4_w3), .ZN(c4_w8) );
  NAND2_X2 g43 ( .A1(n11), .A2(n13), .ZN(c4_w3) );
  OAI22_X2 g39 ( .A1(c3_w0), .A2(c3_w3), .B1(c3_w5), .B2(c3_w7), .ZN(c3_w8) );
  OAI22_X2 g30 ( .A1(c2_w1), .A2(c2_w2), .B1(c2_w5), .B2(c2_w8), .ZN(c2_w9) );
  OAI21_X2 g49 ( .B1(c4_w2), .B2(c4_w6), .A(c4_w8), .ZN(c4_w9) );
  OAI22_X2 g20 ( .A1(c1_w1), .A2(c1_w2), .B1(c1_w5), .B2(c1_w8), .ZN(c1_w9) );
  OAI21_X2 g42 ( .B1(n3), .B2(c4_w0), .A(c4_w1), .ZN(c4_w2) );
  INV_X2 g28 ( .A(n13), .ZN(c2_w7) );
  NAND4_X2 g41 ( .A1(n7), .A2(n11), .A3(n13), .A4(n9), .ZN(c4_w1) );
  NAND3_X2 g40 ( .A1(n11), .A2(n6), .A3(n13), .ZN(c4_w0) );
  INV_X1 U1 ( .A(n10), .ZN(n1) );
  INV_X1 U2 ( .A(n9), .ZN(n2) );
  INV_X1 U3 ( .A(n2), .ZN(n3) );
  INV_X1 U4 ( .A(n12), .ZN(n4) );
  INV_X4 U5 ( .A(n12), .ZN(n13) );
  INV_X2 U6 ( .A(x[3]), .ZN(n12) );
  INV_X2 U7 ( .A(x[2]), .ZN(n5) );
  INV_X4 U8 ( .A(n5), .ZN(n6) );
  BUF_X4 U9 ( .A(x[0]), .Z(n7) );
  INV_X2 U10 ( .A(x[4]), .ZN(n8) );
  INV_X4 U11 ( .A(n8), .ZN(n9) );
  INV_X2 U12 ( .A(x[1]), .ZN(n10) );
  INV_X4 U13 ( .A(n10), .ZN(n11) );
endmodule

