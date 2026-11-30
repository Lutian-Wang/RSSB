/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:56:02 2026
/////////////////////////////////////////////////////////////


module sbox5_89p466 ( x, y );
  input [4:0] x;
  output [4:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c1_w0, c1_w1, c1_w2, c1_w3,
         c1_w4, c1_w5, c2_w0, c2_w1, c2_w2, c2_w3, c2_w4, c2_w5, c2_w6, c2_w7,
         c3_w0, c3_w1, c3_w2, c3_w3, c3_w4, c3_w5, c3_w6, c4_w0, c4_w1, c4_w2,
         c4_w3, c4_w4, c4_w5, c4_w6, c4_w7, n1, n2, n3, n4;
  assign y[0] = c0_w5;
  assign y[1] = c1_w5;
  assign y[2] = c2_w7;
  assign y[3] = c3_w6;
  assign y[4] = c4_w7;

  OAI22_X1 g0 ( .A1(x[0]), .A2(x[2]), .B1(x[3]), .B2(n4), .ZN(c0_w0) );
  NAND3_X1 g1 ( .A1(x[2]), .A2(x[3]), .A3(n4), .ZN(c0_w1) );
  INV_X1 g2 ( .A(c0_w1), .ZN(c0_w2) );
  INV_X1 g3 ( .A(x[3]), .ZN(c0_w3) );
  NAND3_X1 g4 ( .A1(n3), .A2(c0_w3), .A3(x[2]), .ZN(c0_w4) );
  OAI22_X1 g6 ( .A1(x[2]), .A2(n4), .B1(x[3]), .B2(n4), .ZN(c1_w0) );
  OAI21_X1 g7 ( .B1(x[0]), .B2(x[1]), .A(n4), .ZN(c1_w1) );
  INV_X1 g8 ( .A(c1_w1), .ZN(c1_w2) );
  INV_X1 g9 ( .A(x[2]), .ZN(c1_w3) );
  NAND2_X1 g10 ( .A1(n1), .A2(c1_w3), .ZN(c1_w4) );
  OAI21_X1 g12 ( .B1(x[0]), .B2(x[1]), .A(x[2]), .ZN(c2_w0) );
  INV_X1 g13 ( .A(x[1]), .ZN(c2_w1) );
  INV_X1 g14 ( .A(x[0]), .ZN(c2_w2) );
  INV_X1 g15 ( .A(n4), .ZN(c2_w3) );
  OAI21_X1 g16 ( .B1(c2_w1), .B2(c2_w2), .A(c2_w3), .ZN(c2_w4) );
  INV_X1 g17 ( .A(x[2]), .ZN(c2_w5) );
  OAI21_X1 g18 ( .B1(x[3]), .B2(c2_w1), .A(c2_w5), .ZN(c2_w6) );
  NOR2_X1 g20 ( .A1(x[3]), .A2(n4), .ZN(c3_w0) );
  NAND2_X1 g21 ( .A1(x[3]), .A2(n4), .ZN(c3_w1) );
  NAND2_X1 g22 ( .A1(x[0]), .A2(x[1]), .ZN(c3_w2) );
  NAND2_X1 g23 ( .A1(c3_w1), .A2(c3_w2), .ZN(c3_w3) );
  INV_X1 g24 ( .A(n3), .ZN(c3_w4) );
  NAND2_X1 g25 ( .A1(x[2]), .A2(c3_w4), .ZN(c3_w5) );
  NAND2_X1 g27 ( .A1(x[1]), .A2(n4), .ZN(c4_w0) );
  INV_X1 g28 ( .A(c4_w0), .ZN(c4_w1) );
  OAI22_X1 g29 ( .A1(x[0]), .A2(x[3]), .B1(x[1]), .B2(n4), .ZN(c4_w2) );
  INV_X1 g30 ( .A(n4), .ZN(c4_w3) );
  INV_X1 g31 ( .A(x[1]), .ZN(c4_w4) );
  INV_X1 g32 ( .A(x[0]), .ZN(c4_w5) );
  NAND3_X1 g33 ( .A1(c4_w3), .A2(c4_w4), .A3(c4_w5), .ZN(c4_w6) );
  OAI21_X2 g34 ( .B1(c4_w1), .B2(c4_w2), .A(c4_w6), .ZN(c4_w7) );
  OAI21_X2 g19 ( .B1(c2_w0), .B2(c2_w4), .A(c2_w6), .ZN(c2_w7) );
  OAI21_X2 g11 ( .B1(c1_w0), .B2(c1_w2), .A(c1_w4), .ZN(c1_w5) );
  OAI21_X2 g26 ( .B1(c3_w0), .B2(c3_w3), .A(c3_w5), .ZN(c3_w6) );
  OAI21_X2 g5 ( .B1(c0_w0), .B2(c0_w2), .A(c0_w4), .ZN(c0_w5) );
  CLKBUF_X1 U1 ( .A(x[1]), .Z(n1) );
  INV_X1 U2 ( .A(x[0]), .ZN(n2) );
  INV_X1 U3 ( .A(n2), .ZN(n3) );
  BUF_X4 U4 ( .A(x[4]), .Z(n4) );
endmodule

