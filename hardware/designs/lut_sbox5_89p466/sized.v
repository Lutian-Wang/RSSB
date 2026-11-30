/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Sat Nov 21 10:56:04 2026
/////////////////////////////////////////////////////////////


module lut_sbox5_89p466 ( x, y );
  input [4:0] x;
  output [4:0] y;
  wire   n1, n3, n5, n7, n9, n11, n13, n15, n17, n19, n21, n23, n25, n27, n29,
         n31, n33, n35, n37, n39, n41, n43, n45, n47, n49, n51, n53, n55, n57,
         n59, n61, n63, n65, n67, n69, n71, n73, n75, n77, n79, n81, n83, n85,
         n87, n89, n91, n93, n95, n97, n99, n101, n103, n107, n109, n111, n113,
         n115, n117, n119, n121, n123, n125, n127, n129, n131, n133, n135,
         n137, n139, n141, n143, n145, n147, n149, n151, n153, n155, n2, n4,
         n6, n8, n10, n12, n14, n16, n18, n20, n22, n24;
  assign y[0] = n115;
  assign y[1] = n125;
  assign y[2] = n135;
  assign y[3] = n145;
  assign y[4] = n155;

  INV_X1 U2 ( .A(x[0]), .ZN(n1) );
  INV_X1 U4 ( .A(x[1]), .ZN(n3) );
  INV_X1 U8 ( .A(x[3]), .ZN(n7) );
  INV_X1 U10 ( .A(x[4]), .ZN(n9) );
  NAND4_X1 U12 ( .A1(n1), .A2(n3), .A3(n5), .A4(n7), .ZN(n11) );
  NAND4_X1 U14 ( .A1(n6), .A2(n3), .A3(n5), .A4(n7), .ZN(n13) );
  NAND4_X1 U16 ( .A1(n1), .A2(n10), .A3(n5), .A4(n7), .ZN(n15) );
  NAND4_X1 U18 ( .A1(n6), .A2(n10), .A3(n5), .A4(n7), .ZN(n17) );
  NAND4_X1 U20 ( .A1(n1), .A2(n3), .A3(n14), .A4(n7), .ZN(n19) );
  NAND4_X1 U22 ( .A1(n6), .A2(n3), .A3(n14), .A4(n7), .ZN(n21) );
  NAND4_X1 U24 ( .A1(n1), .A2(n10), .A3(n14), .A4(n7), .ZN(n23) );
  NAND4_X1 U26 ( .A1(n6), .A2(n10), .A3(n14), .A4(n7), .ZN(n25) );
  NAND4_X1 U28 ( .A1(n1), .A2(n3), .A3(n5), .A4(n2), .ZN(n27) );
  NAND4_X1 U30 ( .A1(n6), .A2(n3), .A3(n5), .A4(n20), .ZN(n29) );
  NAND4_X1 U32 ( .A1(n1), .A2(n10), .A3(n5), .A4(n2), .ZN(n31) );
  NAND4_X1 U36 ( .A1(n1), .A2(n3), .A3(n14), .A4(n20), .ZN(n35) );
  NAND4_X1 U38 ( .A1(n6), .A2(n3), .A3(n14), .A4(n2), .ZN(n37) );
  NAND4_X1 U40 ( .A1(n1), .A2(n10), .A3(n14), .A4(n20), .ZN(n39) );
  NAND4_X1 U42 ( .A1(n6), .A2(n10), .A3(n14), .A4(n20), .ZN(n41) );
  NOR2_X1 U44 ( .A1(n11), .A2(n24), .ZN(n43) );
  NOR2_X1 U46 ( .A1(n13), .A2(n24), .ZN(n45) );
  NOR2_X1 U48 ( .A1(n15), .A2(n24), .ZN(n47) );
  NOR2_X1 U50 ( .A1(n17), .A2(n24), .ZN(n49) );
  NOR2_X1 U52 ( .A1(n19), .A2(n24), .ZN(n51) );
  NOR2_X1 U54 ( .A1(n21), .A2(n24), .ZN(n53) );
  NOR2_X1 U56 ( .A1(n23), .A2(n24), .ZN(n55) );
  NOR2_X1 U58 ( .A1(n25), .A2(n24), .ZN(n57) );
  NOR2_X1 U60 ( .A1(n27), .A2(n24), .ZN(n59) );
  NOR2_X1 U62 ( .A1(n29), .A2(n24), .ZN(n61) );
  NOR2_X1 U68 ( .A1(n35), .A2(n24), .ZN(n67) );
  NOR2_X1 U70 ( .A1(n37), .A2(n24), .ZN(n69) );
  NOR2_X1 U74 ( .A1(n41), .A2(n24), .ZN(n73) );
  NOR2_X1 U76 ( .A1(n11), .A2(n16), .ZN(n75) );
  NOR2_X1 U80 ( .A1(n15), .A2(n16), .ZN(n79) );
  NOR2_X1 U82 ( .A1(n17), .A2(n16), .ZN(n81) );
  NOR2_X1 U88 ( .A1(n23), .A2(n16), .ZN(n87) );
  NOR2_X1 U90 ( .A1(n25), .A2(n16), .ZN(n89) );
  NOR2_X1 U92 ( .A1(n27), .A2(n16), .ZN(n91) );
  NOR2_X1 U94 ( .A1(n29), .A2(n16), .ZN(n93) );
  NOR2_X1 U96 ( .A1(n31), .A2(n16), .ZN(n95) );
  NOR2_X1 U98 ( .A1(n33), .A2(n16), .ZN(n97) );
  NOR2_X1 U100 ( .A1(n35), .A2(n16), .ZN(n99) );
  NOR2_X1 U102 ( .A1(n37), .A2(n16), .ZN(n101) );
  NOR2_X1 U104 ( .A1(n39), .A2(n16), .ZN(n103) );
  NOR2_X1 U106 ( .A1(n41), .A2(n16) );
  NOR4_X1 U108 ( .A1(n53), .A2(n57), .A3(n61), .A4(n65), .ZN(n107) );
  NOR4_X1 U110 ( .A1(n67), .A2(n69), .A3(n71), .A4(n73), .ZN(n109) );
  NOR4_X1 U112 ( .A1(n77), .A2(n81), .A3(n83), .A4(n85), .ZN(n111) );
  NOR4_X1 U114 ( .A1(n87), .A2(n89), .A3(n93), .A4(n97), .ZN(n113) );
  NAND4_X1 U116 ( .A1(n107), .A2(n109), .A3(n111), .A4(n113), .ZN(n115) );
  NOR4_X1 U118 ( .A1(n47), .A2(n49), .A3(n63), .A4(n65), .ZN(n117) );
  NOR4_X1 U120 ( .A1(n67), .A2(n69), .A3(n71), .A4(n73), .ZN(n119) );
  NOR4_X1 U122 ( .A1(n75), .A2(n79), .A3(n81), .A4(n83), .ZN(n121) );
  NOR4_X1 U124 ( .A1(n91), .A2(n95), .A3(n97), .A4(n99), .ZN(n123) );
  NAND4_X1 U126 ( .A1(n117), .A2(n119), .A3(n121), .A4(n123), .ZN(n125) );
  NOR4_X1 U128 ( .A1(n43), .A2(n45), .A3(n53), .A4(n55), .ZN(n127) );
  NOR4_X1 U134 ( .A1(n91), .A2(n93), .A3(n95), .A4(n97), .ZN(n133) );
  NAND4_X1 U136 ( .A1(n127), .A2(n129), .A3(n131), .A4(n133), .ZN(n135) );
  NOR4_X1 U138 ( .A1(n51), .A2(n55), .A3(n59), .A4(n61), .ZN(n137) );
  NOR4_X1 U142 ( .A1(n75), .A2(n77), .A3(n79), .A4(n83), .ZN(n141) );
  NOR4_X1 U144 ( .A1(n85), .A2(n87), .A3(n99), .A4(n103), .ZN(n143) );
  NAND4_X1 U146 ( .A1(n137), .A2(n139), .A3(n141), .A4(n143), .ZN(n145) );
  NOR4_X1 U148 ( .A1(n43), .A2(n49), .A3(n51), .A4(n57), .ZN(n147) );
  NOR4_X1 U152 ( .A1(n71), .A2(n73), .A3(n77), .A4(n85), .ZN(n151) );
  NOR4_X1 U154 ( .A1(n91), .A2(n93), .A3(n99), .A4(n101), .ZN(n153) );
  NAND4_X1 U156 ( .A1(n147), .A2(n149), .A3(n151), .A4(n153), .ZN(n155) );
  NOR2_X2 U72 ( .A1(n39), .A2(x[4]), .ZN(n71) );
  NOR2_X2 U78 ( .A1(n13), .A2(n16), .ZN(n77) );
  NOR2_X2 U84 ( .A1(n19), .A2(n16), .ZN(n83) );
  NOR2_X2 U86 ( .A1(n21), .A2(n16), .ZN(n85) );
  NOR4_X2 U130 ( .A1(n59), .A2(n61), .A3(n63), .A4(n65), .ZN(n129) );
  NOR4_X2 U150 ( .A1(n59), .A2(n63), .A3(n65), .A4(n67), .ZN(n149) );
  NOR4_X2 U140 ( .A1(n63), .A2(n67), .A3(n69), .A4(n71), .ZN(n139) );
  NOR2_X2 U64 ( .A1(n31), .A2(n24), .ZN(n63) );
  NOR2_X2 U66 ( .A1(n33), .A2(n24), .ZN(n65) );
  NOR4_X1 U132 ( .A1(n69), .A2(n71), .A3(n75), .A4(n77), .ZN(n131) );
  INV_X2 U6 ( .A(x[2]), .ZN(n5) );
  NAND4_X2 U34 ( .A1(n6), .A2(n10), .A3(n5), .A4(n2), .ZN(n33) );
  INV_X1 U1 ( .A(n18), .ZN(n2) );
  INV_X1 U3 ( .A(n18), .ZN(n20) );
  INV_X2 U5 ( .A(n4), .ZN(n6) );
  INV_X1 U7 ( .A(x[0]), .ZN(n4) );
  INV_X1 U9 ( .A(x[1]), .ZN(n8) );
  INV_X2 U11 ( .A(n8), .ZN(n10) );
  INV_X1 U13 ( .A(x[2]), .ZN(n12) );
  INV_X2 U15 ( .A(n12), .ZN(n14) );
  BUF_X4 U17 ( .A(n9), .Z(n16) );
  INV_X1 U19 ( .A(x[3]), .ZN(n18) );
  INV_X1 U21 ( .A(x[4]), .ZN(n22) );
  INV_X4 U23 ( .A(n22), .ZN(n24) );
endmodule

