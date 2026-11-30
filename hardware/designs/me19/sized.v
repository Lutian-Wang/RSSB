/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 15:56:23 2026
/////////////////////////////////////////////////////////////


module me19 ( x, y );
  input [7:0] x;
  output [7:0] y;
  wire   n0, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13, n14, n15,
         n16, n17, n18, n19, n20, n21, n22, n23, n24, n25, n26, n27, n28, n29,
         n30, n31, n32, n33, n34, n35, n36, n37, n38, n39, n40, n41, n42, n43,
         n44, n45, n46, n47, n48, n49, n50, n51, n52, n53, n54, n55, n56, n57,
         n58, n59, n60, n61, n62, n63, n64, n65, n66, n67, n68, n69, n70, n71,
         n72, n73, n74, n75, n76, n77, n78, n79, n80, n81, n82, n83, n84, n85,
         n86, n87, n88, n89, n90, n91, n92, n93, n94, n95, n96, n97, n98, n99,
         n100, n101, n102, n103, n104, n105, n106, n107, n108, n109, n110,
         n111, n112, n113, n114, n115, n116, n117, n118, n119, n120, n121,
         n122, n123, n124, n125, n126, n127, n128, n129, n130, n131, n132,
         n133, n134, n135, n136, n137, n138, n139, n140, n141, n142, n143,
         n144, n145, n146, n147, n148, n149, n150, n151, n152, n153, n154,
         n155, n156, n157, n158, n159;
  assign y[0] = n69;
  assign y[1] = n78;
  assign y[2] = n85;
  assign y[3] = n94;
  assign y[4] = n104;
  assign y[5] = n113;
  assign y[6] = n122;
  assign y[7] = n129;

  NOR2_X1 g2 ( .A1(n137), .A2(n156), .ZN(n2) );
  XOR2_X1 g6 ( .A(n149), .B(n139), .Z(n6) );
  XOR2_X1 g7 ( .A(n133), .B(n6), .Z(n7) );
  NAND2_X1 g8 ( .A1(n142), .A2(n7), .ZN(n8) );
  XOR2_X1 g9 ( .A(n2), .B(n8), .Z(n9) );
  XOR2_X1 g11 ( .A(x[3]), .B(n5), .Z(n11) );
  XOR2_X1 g18 ( .A(n156), .B(n5), .Z(n18) );
  NAND2_X1 g20 ( .A1(n18), .A2(n148), .ZN(n20) );
  XOR2_X1 g21 ( .A(n17), .B(n20), .Z(n21) );
  XOR2_X1 g22 ( .A(n9), .B(n21), .Z(n22) );
  NOR2_X1 g23 ( .A1(n12), .A2(n16), .ZN(n23) );
  XOR2_X1 g25 ( .A(n149), .B(n24), .Z(n25) );
  NAND2_X1 g26 ( .A1(n25), .A2(n14), .ZN(n26) );
  XOR2_X1 g27 ( .A(n23), .B(n26), .Z(n27) );
  XOR2_X1 g28 ( .A(x[6]), .B(n147), .Z(n28) );
  XOR2_X1 g32 ( .A(n31), .B(n20), .Z(n32) );
  NAND2_X1 g34 ( .A1(n33), .A2(n22), .ZN(n34) );
  NOR2_X1 g37 ( .A1(n35), .A2(n36), .ZN(n37) );
  XOR2_X1 g38 ( .A(n28), .B(n18), .Z(n38) );
  NAND2_X1 g39 ( .A1(n38), .A2(n159), .ZN(n39) );
  XOR2_X1 g40 ( .A(n37), .B(n39), .Z(n40) );
  XOR2_X1 g41 ( .A(n17), .B(n31), .Z(n41) );
  XOR2_X1 g43 ( .A(n145), .B(n4), .Z(n43) );
  XOR2_X1 g44 ( .A(n156), .B(n4), .Z(n44) );
  NAND2_X1 g46 ( .A1(n137), .A2(n156), .ZN(n46) );
  NAND2_X1 g48 ( .A1(n35), .A2(n36), .ZN(n48) );
  MUX2_X1 g53 ( .A(n136), .B(n52), .S(n134), .Z(n53) );
  AND2_X1 g54 ( .A1(n53), .A2(n24), .ZN(n54) );
  MUX2_X1 g55 ( .A(1'b1), .B(n22), .S(n42), .Z(n55) );
  MUX2_X1 g56 ( .A(n55), .B(n136), .S(n52), .Z(n56) );
  XOR2_X1 g57 ( .A(n153), .B(n135), .Z(n57) );
  NAND2_X1 g58 ( .A1(n56), .A2(n57), .ZN(n58) );
  MUX2_X1 g60 ( .A(n132), .B(n52), .S(n33), .Z(n60) );
  XOR2_X1 g61 ( .A(n159), .B(n146), .Z(n61) );
  NAND2_X1 g62 ( .A1(n60), .A2(n61), .ZN(n62) );
  MUX2_X1 g63 ( .A(1'b1), .B(n33), .S(n50), .Z(n63) );
  MUX2_X1 g64 ( .A(n63), .B(n132), .S(n52), .Z(n64) );
  XOR2_X1 g65 ( .A(x[6]), .B(n153), .Z(n65) );
  XOR2_X1 g66 ( .A(n148), .B(n65), .Z(n66) );
  NAND2_X1 g67 ( .A1(n64), .A2(n66), .ZN(n67) );
  AND2_X1 g70 ( .A1(n53), .A2(n148), .ZN(n70) );
  NAND2_X1 g71 ( .A1(n56), .A2(n143), .ZN(n71) );
  XOR2_X1 g73 ( .A(n159), .B(n142), .Z(n73) );
  NAND2_X1 g74 ( .A1(n60), .A2(n73), .ZN(n74) );
  XOR2_X1 g75 ( .A(n61), .B(n130), .Z(n75) );
  NAND2_X1 g76 ( .A1(n64), .A2(n75), .ZN(n76) );
  NAND2_X1 g79 ( .A1(n53), .A2(n25), .ZN(n79) );
  NAND2_X1 g80 ( .A1(n56), .A2(n159), .ZN(n80) );
  NAND2_X1 g82 ( .A1(n60), .A2(n44), .ZN(n82) );
  NAND2_X1 g83 ( .A1(n64), .A2(n156), .ZN(n83) );
  XOR2_X1 g86 ( .A(n152), .B(n35), .Z(n86) );
  NAND2_X1 g87 ( .A1(n53), .A2(n86), .ZN(n87) );
  XOR2_X1 g88 ( .A(n131), .B(n135), .Z(n88) );
  NAND2_X1 g89 ( .A1(n56), .A2(n88), .ZN(n89) );
  NAND2_X1 g91 ( .A1(n60), .A2(x[6]), .ZN(n91) );
  NAND2_X1 g92 ( .A1(n64), .A2(n6), .ZN(n92) );
  XOR2_X1 g95 ( .A(n148), .B(n137), .Z(n95) );
  NAND2_X1 g96 ( .A1(n53), .A2(n95), .ZN(n96) );
  XOR2_X1 g97 ( .A(n147), .B(n43), .Z(n97) );
  NAND2_X1 g98 ( .A1(n56), .A2(n97), .ZN(n98) );
  XOR2_X1 g100 ( .A(n159), .B(n135), .Z(n100) );
  NAND2_X1 g101 ( .A1(n60), .A2(n100), .ZN(n101) );
  NAND2_X1 g102 ( .A1(n64), .A2(n65), .ZN(n102) );
  XOR2_X1 g105 ( .A(n147), .B(n142), .Z(n105) );
  AND2_X1 g106 ( .A1(n53), .A2(n105), .ZN(n106) );
  NAND2_X1 g107 ( .A1(n56), .A2(n141), .ZN(n107) );
  NAND2_X1 g109 ( .A1(n60), .A2(n135), .ZN(n109) );
  XOR2_X1 g110 ( .A(n154), .B(n65), .Z(n110) );
  NAND2_X1 g111 ( .A1(n64), .A2(n110), .ZN(n111) );
  AND2_X1 g114 ( .A1(n53), .A2(x[1]), .ZN(n114) );
  XOR2_X1 g115 ( .A(n154), .B(n66), .Z(n115) );
  NAND2_X1 g116 ( .A1(n56), .A2(n115), .ZN(n116) );
  NAND2_X1 g118 ( .A1(n60), .A2(n11), .ZN(n118) );
  XOR2_X1 g119 ( .A(n154), .B(n18), .Z(n119) );
  NAND2_X1 g120 ( .A1(n64), .A2(n119), .ZN(n120) );
  NAND2_X1 g123 ( .A1(n53), .A2(n38), .ZN(n123) );
  NAND2_X1 g124 ( .A1(n56), .A2(n144), .ZN(n124) );
  NAND2_X1 g126 ( .A1(n60), .A2(n7), .ZN(n126) );
  NAND2_X1 g127 ( .A1(n64), .A2(n43), .ZN(n127) );
  XOR2_X2 g10 ( .A(x[5]), .B(x[4]), .Z(n10) );
  XOR2_X2 g19 ( .A(n156), .B(n158), .Z(n19) );
  XOR2_X2 g85 ( .A(n81), .B(n84), .Z(n85) );
  XOR2_X2 g35 ( .A(n19), .B(x[3]), .Z(n35) );
  XOR2_X2 g77 ( .A(n74), .B(n76), .Z(n77) );
  XOR2_X2 g78 ( .A(n72), .B(n77), .Z(n78) );
  XOR2_X2 g15 ( .A(n13), .B(n14), .Z(n15) );
  XOR2_X2 g42 ( .A(n40), .B(n41), .Z(n42) );
  XOR2_X2 g50 ( .A(n47), .B(n49), .Z(n50) );
  XOR2_X2 g68 ( .A(n62), .B(n67), .Z(n68) );
  XOR2_X2 g69 ( .A(n59), .B(n68), .Z(n69) );
  XOR2_X2 g5 ( .A(n151), .B(x[1]), .Z(n5) );
  XOR2_X2 g121 ( .A(n118), .B(n120), .Z(n121) );
  XOR2_X2 g122 ( .A(n117), .B(n121), .Z(n122) );
  XOR2_X2 g112 ( .A(n109), .B(n111), .Z(n112) );
  XOR2_X2 g113 ( .A(n108), .B(n112), .Z(n113) );
  NOR2_X4 g51 ( .A1(n42), .A2(n50), .ZN(n51) );
  XNOR2_X2 g52 ( .A(n34), .B(n51), .ZN(n52) );
  XOR2_X2 g128 ( .A(n126), .B(n127), .Z(n128) );
  XOR2_X2 g129 ( .A(n125), .B(n128), .Z(n129) );
  XOR2_X2 g103 ( .A(n101), .B(n102), .Z(n103) );
  XOR2_X2 g99 ( .A(n96), .B(n98), .Z(n99) );
  XOR2_X2 g104 ( .A(n99), .B(n103), .Z(n104) );
  XOR2_X2 g93 ( .A(n91), .B(n92), .Z(n93) );
  XOR2_X2 g94 ( .A(n90), .B(n93), .Z(n94) );
  XOR2_X1 g47 ( .A(n45), .B(n46), .Z(n47) );
  XOR2_X2 g14 ( .A(x[7]), .B(x[0]), .Z(n14) );
  XOR2_X2 g3 ( .A(x[6]), .B(x[3]), .Z(n3) );
  XOR2_X2 g4 ( .A(n3), .B(n0), .Z(n4) );
  XOR2_X2 g0 ( .A(n151), .B(x[0]), .Z(n0) );
  XOR2_X2 g1 ( .A(n146), .B(n0), .Z(n1) );
  XOR2_X2 g13 ( .A(x[5]), .B(n140), .Z(n13) );
  XOR2_X2 g72 ( .A(n70), .B(n71), .Z(n72) );
  XOR2_X2 g125 ( .A(n123), .B(n124), .Z(n125) );
  XOR2_X2 g117 ( .A(n114), .B(n116), .Z(n117) );
  XOR2_X2 g108 ( .A(n106), .B(n107), .Z(n108) );
  XOR2_X2 g90 ( .A(n87), .B(n89), .Z(n90) );
  XOR2_X1 g30 ( .A(n147), .B(n24), .Z(n30) );
  XOR2_X2 g36 ( .A(n147), .B(n1), .Z(n36) );
  NAND2_X1 g31 ( .A1(n29), .A2(n30), .ZN(n31) );
  XOR2_X1 g29 ( .A(n28), .B(n1), .Z(n29) );
  XOR2_X2 g16 ( .A(n146), .B(n15), .Z(n16) );
  NAND2_X2 g17 ( .A1(n12), .A2(n16), .ZN(n17) );
  XOR2_X2 g81 ( .A(n79), .B(n80), .Z(n81) );
  XOR2_X2 g59 ( .A(n54), .B(n58), .Z(n59) );
  XOR2_X2 g84 ( .A(n82), .B(n83), .Z(n84) );
  XOR2_X2 g24 ( .A(n3), .B(x[1]), .Z(n24) );
  XOR2_X2 g12 ( .A(n159), .B(n11), .Z(n12) );
  XOR2_X2 g49 ( .A(n17), .B(n48), .Z(n49) );
  NOR2_X2 g45 ( .A1(n43), .A2(n44), .ZN(n45) );
  XOR2_X2 g33 ( .A(n27), .B(n32), .Z(n33) );
  CLKBUF_X1 U1 ( .A(n15), .Z(n130) );
  INV_X1 U2 ( .A(n150), .ZN(n140) );
  CLKBUF_X1 U3 ( .A(x[3]), .Z(n131) );
  CLKBUF_X1 U4 ( .A(n42), .Z(n132) );
  CLKBUF_X1 U5 ( .A(n3), .Z(n133) );
  CLKBUF_X1 U6 ( .A(n22), .Z(n134) );
  CLKBUF_X1 U7 ( .A(n15), .Z(n135) );
  CLKBUF_X1 U8 ( .A(n50), .Z(n136) );
  CLKBUF_X1 U9 ( .A(n1), .Z(n137) );
  INV_X1 U10 ( .A(n5), .ZN(n138) );
  INV_X1 U11 ( .A(n138), .ZN(n139) );
  CLKBUF_X1 U12 ( .A(n140), .Z(n141) );
  INV_X4 U13 ( .A(n150), .ZN(n151) );
  CLKBUF_X1 U14 ( .A(n4), .Z(n142) );
  CLKBUF_X1 U15 ( .A(n36), .Z(n143) );
  CLKBUF_X1 U16 ( .A(n29), .Z(n144) );
  CLKBUF_X1 U17 ( .A(n13), .Z(n145) );
  CLKBUF_X1 U18 ( .A(x[1]), .Z(n146) );
  CLKBUF_X1 U19 ( .A(x[4]), .Z(n147) );
  CLKBUF_X1 U20 ( .A(n19), .Z(n148) );
  CLKBUF_X1 U21 ( .A(x[5]), .Z(n149) );
  INV_X2 U22 ( .A(x[2]), .ZN(n150) );
  CLKBUF_X1 U23 ( .A(n149), .Z(n152) );
  CLKBUF_X1 U24 ( .A(n139), .Z(n153) );
  CLKBUF_X1 U25 ( .A(n30), .Z(n154) );
  INV_X1 U26 ( .A(x[7]), .ZN(n155) );
  INV_X1 U27 ( .A(n155), .ZN(n156) );
  INV_X2 U28 ( .A(n10), .ZN(n157) );
  INV_X2 U29 ( .A(n157), .ZN(n158) );
  INV_X1 U30 ( .A(n157), .ZN(n159) );
endmodule

