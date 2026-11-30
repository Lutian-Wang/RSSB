/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:55:46 2026
/////////////////////////////////////////////////////////////


module sbox7_rs_du8_109p789 ( x, y );
  input [6:0] x;
  output [6:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c0_w6, c0_w7, c1_w0, c1_w1,
         c1_w2, c1_w3, c1_w4, c1_w5, c1_w6, c1_w7, c2_w0, c2_w1, c2_w2, c2_w3,
         c2_w4, c2_w5, c2_w6, c2_w7, c3_w0, c3_w1, c3_w2, c3_w3, c3_w4, c3_w5,
         c3_w6, c3_w7, c4_w0, c4_w1, c4_w2, c4_w3, c4_w4, c4_w5, c4_w6, c4_w7,
         c5_w0, c5_w1, c5_w2, c5_w3, c5_w4, c5_w5, c5_w6, c5_w7, c6_w0, c6_w1,
         c6_w2, c6_w3, c6_w4, c6_w5, c6_w6, c6_w7, n1, n2, n3, n4, n5, n6, n7,
         n8, n9, n10, n11, n12, n13, n14, n15, n16, n17, n18, n19, n20, n21,
         n22;
  assign y[0] = c0_w7;
  assign y[1] = c1_w7;
  assign y[2] = c2_w7;
  assign y[3] = c3_w7;
  assign y[4] = c4_w7;
  assign y[5] = c5_w7;
  assign y[6] = c6_w7;

  OAI22_X1 g0 ( .A1(n22), .A2(n14), .B1(n4), .B2(n14), .ZN(c0_w0) );
  INV_X1 g1 ( .A(n19), .ZN(c0_w1) );
  OAI22_X1 g2 ( .A1(n22), .A2(n4), .B1(n7), .B2(c0_w1), .ZN(c0_w2) );
  INV_X1 g3 ( .A(n7), .ZN(c0_w3) );
  NAND2_X1 g4 ( .A1(n3), .A2(n14), .ZN(c0_w4) );
  NAND4_X1 g6 ( .A1(n19), .A2(c0_w3), .A3(c0_w4), .A4(c0_w5), .ZN(c0_w6) );
  OAI21_X1 g7 ( .B1(c0_w0), .B2(c0_w2), .A(c0_w6), .ZN(c0_w7) );
  OAI22_X1 g8 ( .A1(n4), .A2(n16), .B1(n8), .B2(n16), .ZN(c1_w0) );
  INV_X1 g9 ( .A(n22), .ZN(c1_w1) );
  OAI22_X1 g10 ( .A1(n4), .A2(n7), .B1(n12), .B2(c1_w1), .ZN(c1_w2) );
  INV_X1 g11 ( .A(n11), .ZN(c1_w3) );
  NAND2_X1 g12 ( .A1(n7), .A2(n16), .ZN(c1_w4) );
  NAND4_X1 g14 ( .A1(n22), .A2(c1_w3), .A3(c1_w4), .A4(c1_w5), .ZN(c1_w6) );
  OAI21_X1 g15 ( .B1(c1_w0), .B2(c1_w2), .A(c1_w6), .ZN(c1_w7) );
  OAI22_X1 g16 ( .A1(n8), .A2(n19), .B1(n12), .B2(n19), .ZN(c2_w0) );
  INV_X1 g17 ( .A(n2), .ZN(c2_w1) );
  OAI22_X1 g18 ( .A1(n8), .A2(n12), .B1(n14), .B2(c2_w1), .ZN(c2_w2) );
  INV_X1 g19 ( .A(n14), .ZN(c2_w3) );
  NAND2_X1 g20 ( .A1(n11), .A2(n19), .ZN(c2_w4) );
  NAND4_X1 g22 ( .A1(n3), .A2(c2_w3), .A3(c2_w4), .A4(c2_w5), .ZN(c2_w6) );
  OAI21_X1 g23 ( .B1(c2_w0), .B2(c2_w2), .A(c2_w6), .ZN(c2_w7) );
  OAI22_X1 g24 ( .A1(n12), .A2(n22), .B1(n14), .B2(n22), .ZN(c3_w0) );
  INV_X1 g25 ( .A(n6), .ZN(c3_w1) );
  OAI22_X1 g26 ( .A1(n12), .A2(n14), .B1(n16), .B2(c3_w1), .ZN(c3_w2) );
  INV_X1 g27 ( .A(n16), .ZN(c3_w3) );
  NAND2_X1 g28 ( .A1(n14), .A2(n22), .ZN(c3_w4) );
  NAND4_X1 g30 ( .A1(n7), .A2(c3_w3), .A3(c3_w4), .A4(c3_w5), .ZN(c3_w6) );
  OAI21_X1 g31 ( .B1(c3_w0), .B2(c3_w2), .A(c3_w6), .ZN(c3_w7) );
  OAI22_X1 g32 ( .A1(n14), .A2(n3), .B1(n16), .B2(n4), .ZN(c4_w0) );
  INV_X1 g33 ( .A(n10), .ZN(c4_w1) );
  OAI22_X1 g34 ( .A1(n14), .A2(n16), .B1(n19), .B2(c4_w1), .ZN(c4_w2) );
  INV_X1 g35 ( .A(n19), .ZN(c4_w3) );
  NAND2_X1 g36 ( .A1(n16), .A2(n3), .ZN(c4_w4) );
  NAND4_X1 g38 ( .A1(n11), .A2(c4_w3), .A3(c4_w4), .A4(c4_w5), .ZN(c4_w6) );
  OAI21_X1 g39 ( .B1(c4_w0), .B2(c4_w2), .A(c4_w6), .ZN(c4_w7) );
  OAI22_X1 g40 ( .A1(n16), .A2(n7), .B1(n19), .B2(n8), .ZN(c5_w0) );
  INV_X1 g41 ( .A(n13), .ZN(c5_w1) );
  OAI22_X1 g42 ( .A1(n16), .A2(n19), .B1(n22), .B2(c5_w1), .ZN(c5_w2) );
  INV_X1 g43 ( .A(n22), .ZN(c5_w3) );
  NAND2_X1 g44 ( .A1(n19), .A2(n8), .ZN(c5_w4) );
  NAND4_X1 g46 ( .A1(n13), .A2(c5_w3), .A3(c5_w4), .A4(c5_w5), .ZN(c5_w6) );
  OAI21_X1 g47 ( .B1(c5_w0), .B2(c5_w2), .A(c5_w6), .ZN(c5_w7) );
  OAI22_X1 g48 ( .A1(n19), .A2(n11), .B1(n22), .B2(n11), .ZN(c6_w0) );
  INV_X1 g49 ( .A(n15), .ZN(c6_w1) );
  OAI22_X1 g50 ( .A1(n19), .A2(n22), .B1(n3), .B2(c6_w1), .ZN(c6_w2) );
  INV_X1 g51 ( .A(n3), .ZN(c6_w3) );
  NAND2_X1 g52 ( .A1(n22), .A2(n11), .ZN(c6_w4) );
  NAND4_X1 g54 ( .A1(n15), .A2(c6_w3), .A3(c6_w4), .A4(c6_w5), .ZN(c6_w6) );
  OAI21_X1 g55 ( .B1(c6_w0), .B2(c6_w2), .A(c6_w6), .ZN(c6_w7) );
  OAI21_X2 g13 ( .B1(n8), .B2(n15), .A(n3), .ZN(c1_w5) );
  OAI21_X2 g5 ( .B1(n3), .B2(n13), .A(n22), .ZN(c0_w5) );
  OAI21_X2 g37 ( .B1(n16), .B2(n3), .A(n14), .ZN(c4_w5) );
  OAI21_X2 g29 ( .B1(n14), .B2(n21), .A(n11), .ZN(c3_w5) );
  OAI21_X2 g21 ( .B1(n11), .B2(n18), .A(n8), .ZN(c2_w5) );
  OAI21_X2 g53 ( .B1(n22), .B2(n11), .A(n19), .ZN(c6_w5) );
  OAI21_X2 g45 ( .B1(n19), .B2(n8), .A(n16), .ZN(c5_w5) );
  BUF_X2 U1 ( .A(x[5]), .Z(n15) );
  BUF_X2 U2 ( .A(x[4]), .Z(n13) );
  INV_X8 U3 ( .A(n17), .ZN(n19) );
  INV_X8 U4 ( .A(n20), .ZN(n22) );
  INV_X4 U5 ( .A(x[1]), .ZN(n1) );
  INV_X1 U6 ( .A(n1), .ZN(n2) );
  INV_X4 U7 ( .A(n1), .ZN(n3) );
  INV_X2 U8 ( .A(n1), .ZN(n4) );
  INV_X4 U9 ( .A(x[2]), .ZN(n5) );
  INV_X1 U10 ( .A(n5), .ZN(n6) );
  INV_X2 U11 ( .A(n5), .ZN(n7) );
  INV_X4 U12 ( .A(n5), .ZN(n8) );
  INV_X4 U13 ( .A(x[3]), .ZN(n9) );
  INV_X1 U14 ( .A(n9), .ZN(n10) );
  INV_X4 U15 ( .A(n9), .ZN(n11) );
  INV_X2 U16 ( .A(n9), .ZN(n12) );
  BUF_X4 U17 ( .A(x[4]), .Z(n14) );
  BUF_X4 U18 ( .A(x[5]), .Z(n16) );
  INV_X4 U19 ( .A(x[6]), .ZN(n17) );
  INV_X1 U20 ( .A(n17), .ZN(n18) );
  INV_X4 U21 ( .A(x[0]), .ZN(n20) );
  INV_X1 U22 ( .A(n20), .ZN(n21) );
endmodule

