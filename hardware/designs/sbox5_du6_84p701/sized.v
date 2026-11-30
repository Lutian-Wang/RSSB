/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:55:30 2026
/////////////////////////////////////////////////////////////


module sbox5_du6_84p701 ( x, y );
  input [4:0] x;
  output [4:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c1_w0, c1_w1, c1_w2, c1_w3,
         c1_w4, c1_w5, c2_w0, c2_w1, c2_w2, c2_w3, c2_w4, c2_w5, c3_w0, c3_w1,
         c3_w2, c3_w3, c3_w4, c3_w5, c4_w0, c4_w1, c4_w2, c4_w3, c4_w4, c4_w5,
         n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13, n14, n15;
  assign y[0] = c0_w5;
  assign y[1] = c1_w5;
  assign y[2] = c2_w5;
  assign y[3] = c3_w5;
  assign y[4] = c4_w5;

  NAND3_X1 g0 ( .A1(n6), .A2(n9), .A3(n3), .ZN(c0_w0) );
  INV_X1 g1 ( .A(n15), .ZN(c0_w1) );
  INV_X1 g3 ( .A(n2), .ZN(c0_w3) );
  NAND2_X1 g4 ( .A1(n12), .A2(c0_w3), .ZN(c0_w4) );
  NAND3_X1 g6 ( .A1(n6), .A2(n12), .A3(n15), .ZN(c1_w0) );
  INV_X1 g7 ( .A(n11), .ZN(c1_w1) );
  NAND2_X1 g8 ( .A1(n9), .A2(c1_w1), .ZN(c1_w2) );
  INV_X1 g9 ( .A(n2), .ZN(c1_w3) );
  NAND2_X1 g10 ( .A1(n15), .A2(c1_w3), .ZN(c1_w4) );
  NAND3_X1 g12 ( .A1(n9), .A2(n12), .A3(n15), .ZN(c2_w0) );
  INV_X1 g13 ( .A(n5), .ZN(c2_w1) );
  NAND2_X1 g14 ( .A1(n9), .A2(c2_w1), .ZN(c2_w2) );
  INV_X1 g15 ( .A(n14), .ZN(c2_w3) );
  NAND2_X1 g16 ( .A1(n3), .A2(c2_w3), .ZN(c2_w4) );
  NAND3_X1 g18 ( .A1(n9), .A2(n15), .A3(n3), .ZN(c3_w0) );
  INV_X1 g19 ( .A(n8), .ZN(c3_w1) );
  NAND2_X1 g20 ( .A1(n6), .A2(c3_w1), .ZN(c3_w2) );
  INV_X1 g21 ( .A(n11), .ZN(c3_w3) );
  NAND2_X1 g22 ( .A1(n3), .A2(c3_w3), .ZN(c3_w4) );
  NAND3_X1 g24 ( .A1(n6), .A2(n12), .A3(n3), .ZN(c4_w0) );
  INV_X1 g25 ( .A(n5), .ZN(c4_w1) );
  NAND2_X1 g26 ( .A1(n15), .A2(c4_w1), .ZN(c4_w2) );
  INV_X1 g27 ( .A(n8), .ZN(c4_w3) );
  NAND2_X1 g28 ( .A1(n12), .A2(c4_w3), .ZN(c4_w4) );
  NAND3_X2 g11 ( .A1(c1_w0), .A2(c1_w2), .A3(c1_w4), .ZN(c1_w5) );
  NAND3_X2 g5 ( .A1(c0_w0), .A2(c0_w2), .A3(c0_w4), .ZN(c0_w5) );
  NAND2_X2 g2 ( .A1(n6), .A2(c0_w1), .ZN(c0_w2) );
  NAND3_X2 g29 ( .A1(c4_w0), .A2(c4_w2), .A3(c4_w4), .ZN(c4_w5) );
  NAND3_X2 g23 ( .A1(c3_w0), .A2(c3_w2), .A3(c3_w4), .ZN(c3_w5) );
  NAND3_X2 g17 ( .A1(c2_w0), .A2(c2_w2), .A3(c2_w4), .ZN(c2_w5) );
  INV_X2 U1 ( .A(x[4]), .ZN(n1) );
  INV_X2 U2 ( .A(n1), .ZN(n2) );
  INV_X2 U3 ( .A(n1), .ZN(n3) );
  INV_X2 U4 ( .A(n10), .ZN(n12) );
  INV_X2 U5 ( .A(x[0]), .ZN(n4) );
  INV_X2 U6 ( .A(n4), .ZN(n5) );
  INV_X2 U7 ( .A(n4), .ZN(n6) );
  INV_X2 U8 ( .A(x[1]), .ZN(n7) );
  INV_X2 U9 ( .A(n7), .ZN(n8) );
  INV_X2 U10 ( .A(n7), .ZN(n9) );
  INV_X2 U11 ( .A(x[2]), .ZN(n10) );
  INV_X2 U12 ( .A(n10), .ZN(n11) );
  INV_X2 U13 ( .A(x[3]), .ZN(n13) );
  INV_X2 U14 ( .A(n13), .ZN(n14) );
  INV_X4 U15 ( .A(n13), .ZN(n15) );
endmodule

