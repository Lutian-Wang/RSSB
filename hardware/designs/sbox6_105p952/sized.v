/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:56:06 2026
/////////////////////////////////////////////////////////////


module sbox6_105p952 ( x, y );
  input [5:0] x;
  output [5:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c0_w6, c0_w7, c1_w0, c1_w1,
         c1_w2, c1_w3, c1_w4, c1_w5, c1_w6, c1_w7, c2_w0, c2_w1, c2_w2, c2_w3,
         c2_w4, c2_w5, c2_w6, c2_w7, c3_w0, c3_w1, c3_w2, c3_w3, c3_w4, c3_w5,
         c3_w6, c3_w7, c4_w0, c4_w1, c4_w2, c4_w3, c4_w4, c4_w5, c4_w6, c4_w7,
         c5_w0, c5_w1, c5_w2, c5_w3, c5_w4, c5_w5, c5_w6, c5_w7, n1, n2, n3,
         n4, n5, n6, n7, n8, n9, n10;
  assign y[0] = c0_w7;
  assign y[1] = c1_w7;
  assign y[2] = c2_w7;
  assign y[3] = c3_w7;
  assign y[4] = c4_w7;
  assign y[5] = c5_w7;

  OAI22_X1 g0 ( .A1(n10), .A2(n1), .B1(n1), .B2(n9), .ZN(c0_w0) );
  NAND3_X1 g2 ( .A1(n10), .A2(n1), .A3(n6), .ZN(c0_w2) );
  NOR2_X1 g4 ( .A1(n1), .A2(n4), .ZN(c0_w4) );
  OAI21_X1 g5 ( .B1(n10), .B2(n9), .A(n6), .ZN(c0_w5) );
  OAI21_X1 g6 ( .B1(n6), .B2(c0_w4), .A(c0_w5), .ZN(c0_w6) );
  INV_X1 g8 ( .A(n3), .ZN(c1_w0) );
  INV_X1 g9 ( .A(n4), .ZN(c1_w1) );
  NAND3_X1 g10 ( .A1(n10), .A2(c1_w0), .A3(c1_w1), .ZN(c1_w2) );
  NAND2_X1 g11 ( .A1(n1), .A2(n3), .ZN(c1_w3) );
  NAND3_X1 g12 ( .A1(n4), .A2(c1_w3), .A3(n6), .ZN(c1_w4) );
  NAND2_X1 g13 ( .A1(n4), .A2(n6), .ZN(c1_w5) );
  NAND3_X1 g14 ( .A1(n1), .A2(c1_w5), .A3(n3), .ZN(c1_w6) );
  NAND3_X1 g15 ( .A1(c1_w2), .A2(c1_w4), .A3(c1_w6), .ZN(c1_w7) );
  INV_X1 g16 ( .A(n9), .ZN(c2_w0) );
  INV_X1 g17 ( .A(n10), .ZN(c2_w1) );
  NAND3_X1 g18 ( .A1(n6), .A2(c2_w0), .A3(c2_w1), .ZN(c2_w2) );
  NAND2_X1 g19 ( .A1(n10), .A2(n3), .ZN(c2_w3) );
  NAND3_X1 g20 ( .A1(n4), .A2(c2_w3), .A3(n9), .ZN(c2_w4) );
  NAND2_X1 g21 ( .A1(n4), .A2(n9), .ZN(c2_w5) );
  NAND3_X1 g22 ( .A1(n10), .A2(c2_w5), .A3(n3), .ZN(c2_w6) );
  NAND3_X1 g23 ( .A1(c2_w2), .A2(c2_w4), .A3(c2_w6), .ZN(c2_w7) );
  OAI22_X1 g24 ( .A1(n10), .A2(n4), .B1(n10), .B2(n3), .ZN(c3_w0) );
  NAND3_X1 g26 ( .A1(n10), .A2(n9), .A3(n3), .ZN(c3_w2) );
  OAI21_X1 g27 ( .B1(n9), .B2(c3_w1), .A(c3_w2), .ZN(c3_w3) );
  NOR2_X1 g28 ( .A1(n10), .A2(n1), .ZN(c3_w4) );
  OAI21_X1 g29 ( .B1(n4), .B2(n3), .A(n9), .ZN(c3_w5) );
  OAI21_X1 g30 ( .B1(n9), .B2(c3_w4), .A(c3_w5), .ZN(c3_w6) );
  OAI22_X1 g32 ( .A1(n10), .A2(n6), .B1(n9), .B2(n6), .ZN(c4_w0) );
  NAND3_X1 g34 ( .A1(n1), .A2(n9), .A3(n6), .ZN(c4_w2) );
  NOR2_X1 g36 ( .A1(n6), .A2(n3), .ZN(c4_w4) );
  OAI21_X1 g37 ( .B1(n10), .B2(n9), .A(n1), .ZN(c4_w5) );
  OAI22_X1 g40 ( .A1(n1), .A2(n4), .B1(n4), .B2(n6), .ZN(c5_w0) );
  NAND3_X1 g42 ( .A1(n4), .A2(n6), .A3(n3), .ZN(c5_w2) );
  NOR2_X1 g44 ( .A1(n4), .A2(n9), .ZN(c5_w4) );
  OAI21_X1 g45 ( .B1(n1), .B2(n6), .A(n3), .ZN(c5_w5) );
  OAI21_X1 g46 ( .B1(n3), .B2(c5_w4), .A(c5_w5), .ZN(c5_w6) );
  OAI21_X2 g47 ( .B1(c5_w0), .B2(c5_w3), .A(c5_w6), .ZN(c5_w7) );
  OAI21_X2 g31 ( .B1(c3_w0), .B2(c3_w3), .A(c3_w6), .ZN(c3_w7) );
  OAI21_X2 g7 ( .B1(c0_w0), .B2(c0_w3), .A(c0_w6), .ZN(c0_w7) );
  OAI21_X2 g39 ( .B1(c4_w0), .B2(c4_w3), .A(c4_w6), .ZN(c4_w7) );
  OAI21_X1 g38 ( .B1(n1), .B2(c4_w4), .A(c4_w5), .ZN(c4_w6) );
  OAI21_X2 g1 ( .B1(n10), .B2(n8), .A(n9), .ZN(c0_w1) );
  OAI21_X2 g33 ( .B1(n9), .B2(n6), .A(n10), .ZN(c4_w1) );
  OAI21_X2 g41 ( .B1(n4), .B2(n9), .A(n1), .ZN(c5_w1) );
  OAI21_X2 g3 ( .B1(n6), .B2(c0_w1), .A(c0_w2), .ZN(c0_w3) );
  OAI21_X2 g35 ( .B1(n1), .B2(c4_w1), .A(c4_w2), .ZN(c4_w3) );
  OAI21_X2 g43 ( .B1(n3), .B2(c5_w1), .A(c5_w2), .ZN(c5_w3) );
  OAI21_X2 g25 ( .B1(n10), .B2(n8), .A(n4), .ZN(c3_w1) );
  INV_X4 U1 ( .A(n7), .ZN(n1) );
  INV_X2 U2 ( .A(n7), .ZN(n8) );
  BUF_X8 U3 ( .A(x[3]), .Z(n9) );
  INV_X1 U4 ( .A(x[5]), .ZN(n2) );
  INV_X2 U5 ( .A(n2), .ZN(n3) );
  BUF_X4 U6 ( .A(x[2]), .Z(n4) );
  INV_X2 U7 ( .A(x[4]), .ZN(n5) );
  INV_X4 U8 ( .A(n5), .ZN(n6) );
  INV_X2 U9 ( .A(x[1]), .ZN(n7) );
  BUF_X4 U10 ( .A(x[0]), .Z(n10) );
endmodule

