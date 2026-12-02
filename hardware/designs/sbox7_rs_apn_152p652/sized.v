/////////////////////////////////////////////////////////////
// Created by: Synopsys DC Expert(TM) in wire load mode
// Version   : L-2016.03-SP1
// Date      : Wed Dec  2 13:57:05 2026
/////////////////////////////////////////////////////////////


module sbox7_rs_apn_152p652 ( x, y );
  input [6:0] x;
  output [6:0] y;
  wire   c0_w0, c0_w1, c0_w2, c0_w3, c0_w4, c0_w5, c0_w6, c0_w7, c0_w8, c0_w9,
         c0_w10, c0_w11, c0_w12, c0_w13, c0_w14, c0_w15, c0_w16, c0_w17,
         c0_w18, c0_w19, c0_w20, c0_w21, c0_w22, c0_w23, c0_w24, c0_w25,
         c0_w26, c0_w27, c0_w28, c0_w29, c0_w30, c0_w31, c0_w32, c0_w33,
         c0_w34, c0_w35, c0_w36, c0_w37, c0_w38, c0_w39, c0_w40, c0_w41,
         c0_w42, c0_w43, c0_w44, c0_w45, c0_w46, c1_w0, c1_w1, c1_w2, c1_w3,
         c1_w4, c1_w5, c1_w6, c1_w7, c1_w8, c1_w9, c1_w10, c1_w11, c1_w12,
         c1_w13, c1_w14, c1_w15, c1_w16, c1_w17, c1_w18, c1_w19, c1_w20,
         c1_w21, c1_w22, c1_w23, c1_w24, c1_w25, c1_w26, c1_w27, c1_w28,
         c1_w29, c1_w30, c1_w31, c1_w32, c1_w33, c1_w34, c1_w35, c1_w36,
         c1_w37, c1_w38, c1_w39, c1_w40, c1_w41, c1_w42, c1_w43, c1_w44,
         c1_w45, c1_w46, c2_w0, c2_w1, c2_w2, c2_w3, c2_w4, c2_w5, c2_w6,
         c2_w7, c2_w8, c2_w9, c2_w10, c2_w11, c2_w12, c2_w13, c2_w14, c2_w15,
         c2_w16, c2_w17, c2_w18, c2_w19, c2_w20, c2_w21, c2_w22, c2_w23,
         c2_w24, c2_w25, c2_w26, c2_w27, c2_w28, c2_w29, c2_w30, c2_w31,
         c2_w32, c2_w33, c2_w34, c2_w35, c2_w36, c2_w37, c2_w38, c2_w39,
         c2_w40, c2_w41, c2_w42, c2_w43, c2_w44, c2_w45, c2_w46, c3_w0, c3_w1,
         c3_w2, c3_w3, c3_w4, c3_w5, c3_w6, c3_w7, c3_w8, c3_w9, c3_w10,
         c3_w11, c3_w12, c3_w13, c3_w14, c3_w15, c3_w16, c3_w17, c3_w18,
         c3_w19, c3_w20, c3_w21, c3_w22, c3_w23, c3_w24, c3_w25, c3_w26,
         c3_w27, c3_w28, c3_w29, c3_w30, c3_w31, c3_w32, c3_w33, c3_w34,
         c3_w35, c3_w36, c3_w37, c3_w38, c3_w39, c3_w40, c3_w41, c3_w42,
         c3_w43, c3_w44, c3_w45, c3_w46, c4_w0, c4_w1, c4_w2, c4_w3, c4_w4,
         c4_w5, c4_w6, c4_w7, c4_w8, c4_w9, c4_w10, c4_w11, c4_w12, c4_w13,
         c4_w14, c4_w15, c4_w16, c4_w17, c4_w18, c4_w19, c4_w20, c4_w21,
         c4_w22, c4_w23, c4_w24, c4_w25, c4_w26, c4_w27, c4_w28, c4_w29,
         c4_w30, c4_w31, c4_w32, c4_w33, c4_w34, c4_w35, c4_w36, c4_w37,
         c4_w38, c4_w39, c4_w40, c4_w41, c4_w42, c4_w43, c4_w44, c4_w45,
         c4_w46, c5_w0, c5_w1, c5_w2, c5_w3, c5_w4, c5_w5, c5_w6, c5_w7, c5_w8,
         c5_w9, c5_w10, c5_w11, c5_w12, c5_w13, c5_w14, c5_w15, c5_w16, c5_w17,
         c5_w18, c5_w19, c5_w20, c5_w21, c5_w22, c5_w23, c5_w24, c5_w25,
         c5_w26, c5_w27, c5_w28, c5_w29, c5_w30, c5_w31, c5_w32, c5_w33,
         c5_w34, c5_w35, c5_w36, c5_w37, c5_w38, c5_w39, c5_w40, c5_w41,
         c5_w42, c5_w43, c5_w44, c5_w45, c5_w46, c6_w0, c6_w1, c6_w2, c6_w3,
         c6_w4, c6_w5, c6_w6, c6_w7, c6_w8, c6_w9, c6_w10, c6_w11, c6_w12,
         c6_w13, c6_w14, c6_w15, c6_w16, c6_w17, c6_w18, c6_w19, c6_w20,
         c6_w21, c6_w22, c6_w23, c6_w24, c6_w25, c6_w26, c6_w27, c6_w28,
         c6_w29, c6_w30, c6_w31, c6_w32, c6_w33, c6_w34, c6_w35, c6_w36,
         c6_w37, c6_w38, c6_w39, c6_w40, c6_w41, c6_w42, c6_w43, c6_w44,
         c6_w45, c6_w46, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12,
         n13, n14, n15, n16, n17, n18, n19, n20, n21, n22, n23, n24, n25, n26,
         n27, n28, n29, n30, n31, n32, n33, n34, n35;
  assign y[0] = c0_w46;
  assign y[1] = c1_w46;
  assign y[2] = c2_w46;
  assign y[3] = c3_w46;
  assign y[4] = c4_w46;
  assign y[5] = c5_w46;
  assign y[6] = c6_w46;

  INV_X1 u0_0 ( .A(n9), .ZN(c0_w0) );
  OAI21_X1 u0_1 ( .B1(n33), .B2(n31), .A(c0_w0), .ZN(c0_w1) );
  INV_X1 u0_2 ( .A(n6), .ZN(c0_w2) );
  INV_X1 u0_3 ( .A(n31), .ZN(c0_w3) );
  NAND2_X1 u0_4 ( .A1(c0_w2), .A2(c0_w3), .ZN(c0_w4) );
  INV_X1 u0_5 ( .A(n3), .ZN(c0_w5) );
  OAI21_X1 u0_6 ( .B1(c0_w2), .B2(c0_w5), .A(n33), .ZN(c0_w6) );
  OAI21_X1 u0_7 ( .B1(n27), .B2(n35), .A(n25), .ZN(c0_w7) );
  INV_X1 u0_8 ( .A(c0_w7), .ZN(c0_w8) );
  INV_X1 u0_9 ( .A(n21), .ZN(c0_w9) );
  INV_X1 u0_10 ( .A(n12), .ZN(c0_w10) );
  OAI21_X1 u0_11 ( .B1(c0_w9), .B2(c0_w10), .A(n25), .ZN(c0_w11) );
  OAI21_X1 u0_12 ( .B1(n35), .B2(n33), .A(n25), .ZN(c0_w12) );
  OAI21_X1 u0_13 ( .B1(n23), .B2(n27), .A(n25), .ZN(c0_w13) );
  INV_X1 u0_14 ( .A(c0_w13), .ZN(c0_w14) );
  INV_X1 u0_15 ( .A(n18), .ZN(c0_w15) );
  OAI21_X1 u0_16 ( .B1(n29), .B2(n31), .A(c0_w15), .ZN(c0_w16) );
  OAI21_X1 u0_17 ( .B1(c0_w10), .B2(c0_w10), .A(c0_w9), .ZN(c0_w17) );
  OAI21_X1 u0_18 ( .B1(n25), .B2(n27), .A(n23), .ZN(c0_w18) );
  OAI21_X1 u0_19 ( .B1(c0_w0), .B2(c0_w0), .A(c0_w0), .ZN(c0_w19) );
  OAI21_X1 u0_20 ( .B1(c0_w5), .B2(n29), .A(n35), .ZN(c0_w20) );
  NAND2_X1 u0_21 ( .A1(c0_w15), .A2(c0_w10), .ZN(c0_w21) );
  NAND2_X1 u0_22 ( .A1(c0_w15), .A2(n31), .ZN(c0_w22) );
  OAI21_X1 u0_23 ( .B1(c0_w9), .B2(n23), .A(c0_w2), .ZN(c0_w23) );
  OAI21_X1 u0_24 ( .B1(c0_w15), .B2(n31), .A(n25), .ZN(c0_w24) );
  OAI21_X1 u0_25 ( .B1(c0_w5), .B2(n35), .A(n33), .ZN(c0_w25) );
  NAND2_X1 u0_26 ( .A1(c0_w10), .A2(n31), .ZN(c0_w26) );
  OAI21_X1 u0_27 ( .B1(n35), .B2(n33), .A(n31), .ZN(c0_w27) );
  INV_X1 u0_28 ( .A(c0_w27), .ZN(c0_w28) );
  OAI21_X1 u0_29 ( .B1(n35), .B2(n23), .A(c0_w0), .ZN(c0_w29) );
  OAI21_X1 u0_30 ( .B1(c0_w2), .B2(n35), .A(c0_w10), .ZN(c0_w30) );
  OAI21_X1 u0_31 ( .B1(c0_w3), .B2(n25), .A(n29), .ZN(c0_w31) );
  OAI21_X1 u0_32 ( .B1(c0_w15), .B2(n25), .A(c0_w2), .ZN(c0_w32) );
  OAI21_X1 u0_33 ( .B1(c0_w5), .B2(n25), .A(n27), .ZN(c0_w33) );
  INV_X1 u0_34 ( .A(c0_w1), .ZN(c0_w34) );
  OAI21_X1 u0_35 ( .B1(c0_w4), .B2(c0_w6), .A(c0_w8), .ZN(c0_w35) );
  OAI21_X1 u0_36 ( .B1(c0_w11), .B2(c0_w12), .A(c0_w14), .ZN(c0_w36) );
  OAI21_X1 u0_37 ( .B1(c0_w16), .B2(c0_w17), .A(c0_w18), .ZN(c0_w37) );
  OAI21_X1 u0_38 ( .B1(c0_w10), .B2(c0_w19), .A(c0_w20), .ZN(c0_w38) );
  OAI21_X1 u0_39 ( .B1(c0_w21), .B2(c0_w22), .A(c0_w23), .ZN(c0_w39) );
  OAI21_X1 u0_40 ( .B1(c0_w24), .B2(c0_w25), .A(c0_w26), .ZN(c0_w40) );
  OAI21_X1 u0_41 ( .B1(c0_w28), .B2(c0_w29), .A(c0_w30), .ZN(c0_w41) );
  OAI21_X1 u0_42 ( .B1(c0_w31), .B2(c0_w32), .A(c0_w33), .ZN(c0_w42) );
  OAI21_X1 u0_43 ( .B1(c0_w34), .B2(c0_w35), .A(c0_w36), .ZN(c0_w43) );
  OAI21_X1 u0_44 ( .B1(c0_w37), .B2(c0_w38), .A(c0_w39), .ZN(c0_w44) );
  OAI21_X1 u0_45 ( .B1(c0_w40), .B2(c0_w41), .A(c0_w42), .ZN(c0_w45) );
  INV_X1 u1_47 ( .A(n3), .ZN(c1_w0) );
  OAI21_X1 u1_48 ( .B1(n23), .B2(n33), .A(c1_w0), .ZN(c1_w1) );
  INV_X1 u1_49 ( .A(n21), .ZN(c1_w2) );
  INV_X1 u1_50 ( .A(n33), .ZN(c1_w3) );
  NAND2_X1 u1_51 ( .A1(c1_w2), .A2(c1_w3), .ZN(c1_w4) );
  INV_X1 u1_52 ( .A(n18), .ZN(c1_w5) );
  OAI21_X1 u1_53 ( .B1(c1_w2), .B2(c1_w5), .A(n23), .ZN(c1_w6) );
  OAI21_X1 u1_54 ( .B1(n29), .B2(n25), .A(n27), .ZN(c1_w7) );
  INV_X1 u1_55 ( .A(c1_w7), .ZN(c1_w8) );
  INV_X1 u1_56 ( .A(n15), .ZN(c1_w9) );
  INV_X1 u1_57 ( .A(n6), .ZN(c1_w10) );
  OAI21_X1 u1_58 ( .B1(c1_w9), .B2(c1_w10), .A(n27), .ZN(c1_w11) );
  OAI21_X1 u1_59 ( .B1(n25), .B2(n23), .A(n27), .ZN(c1_w12) );
  OAI21_X1 u1_60 ( .B1(n35), .B2(n29), .A(n27), .ZN(c1_w13) );
  INV_X1 u1_61 ( .A(c1_w13), .ZN(c1_w14) );
  INV_X1 u1_62 ( .A(n12), .ZN(c1_w15) );
  OAI21_X1 u1_63 ( .B1(n31), .B2(n33), .A(c1_w15), .ZN(c1_w16) );
  OAI21_X1 u1_64 ( .B1(c1_w10), .B2(c1_w10), .A(c1_w9), .ZN(c1_w17) );
  OAI21_X1 u1_65 ( .B1(n27), .B2(n29), .A(n35), .ZN(c1_w18) );
  OAI21_X1 u1_66 ( .B1(c1_w0), .B2(c1_w0), .A(c1_w0), .ZN(c1_w19) );
  OAI21_X1 u1_67 ( .B1(c1_w5), .B2(n31), .A(n25), .ZN(c1_w20) );
  NAND2_X1 u1_68 ( .A1(c1_w15), .A2(c1_w10), .ZN(c1_w21) );
  NAND2_X1 u1_69 ( .A1(c1_w15), .A2(n33), .ZN(c1_w22) );
  OAI21_X1 u1_70 ( .B1(c1_w9), .B2(n35), .A(c1_w2), .ZN(c1_w23) );
  OAI21_X1 u1_71 ( .B1(c1_w15), .B2(n33), .A(n27), .ZN(c1_w24) );
  OAI21_X1 u1_72 ( .B1(c1_w5), .B2(n25), .A(n23), .ZN(c1_w25) );
  NAND2_X1 u1_73 ( .A1(c1_w10), .A2(n33), .ZN(c1_w26) );
  OAI21_X1 u1_74 ( .B1(n25), .B2(n23), .A(n33), .ZN(c1_w27) );
  INV_X1 u1_75 ( .A(c1_w27), .ZN(c1_w28) );
  OAI21_X1 u1_76 ( .B1(n25), .B2(n35), .A(c1_w0), .ZN(c1_w29) );
  OAI21_X1 u1_77 ( .B1(c1_w2), .B2(n25), .A(c1_w10), .ZN(c1_w30) );
  OAI21_X1 u1_78 ( .B1(c1_w3), .B2(n27), .A(n31), .ZN(c1_w31) );
  OAI21_X1 u1_79 ( .B1(c1_w15), .B2(n27), .A(c1_w2), .ZN(c1_w32) );
  OAI21_X1 u1_80 ( .B1(c1_w5), .B2(n27), .A(n29), .ZN(c1_w33) );
  INV_X1 u1_81 ( .A(c1_w1), .ZN(c1_w34) );
  OAI21_X1 u1_82 ( .B1(c1_w4), .B2(c1_w6), .A(c1_w8), .ZN(c1_w35) );
  OAI21_X1 u1_83 ( .B1(c1_w11), .B2(c1_w12), .A(c1_w14), .ZN(c1_w36) );
  OAI21_X1 u1_84 ( .B1(c1_w16), .B2(c1_w17), .A(c1_w18), .ZN(c1_w37) );
  OAI21_X1 u1_85 ( .B1(c1_w10), .B2(c1_w19), .A(c1_w20), .ZN(c1_w38) );
  OAI21_X1 u1_86 ( .B1(c1_w21), .B2(c1_w22), .A(c1_w23), .ZN(c1_w39) );
  OAI21_X1 u1_87 ( .B1(c1_w24), .B2(c1_w25), .A(c1_w26), .ZN(c1_w40) );
  OAI21_X1 u1_88 ( .B1(c1_w28), .B2(c1_w29), .A(c1_w30), .ZN(c1_w41) );
  OAI21_X1 u1_89 ( .B1(c1_w31), .B2(c1_w32), .A(c1_w33), .ZN(c1_w42) );
  OAI21_X1 u1_90 ( .B1(c1_w34), .B2(c1_w35), .A(c1_w36), .ZN(c1_w43) );
  OAI21_X1 u1_91 ( .B1(c1_w37), .B2(c1_w38), .A(c1_w39), .ZN(c1_w44) );
  OAI21_X1 u1_92 ( .B1(c1_w40), .B2(c1_w41), .A(c1_w42), .ZN(c1_w45) );
  INV_X1 u2_94 ( .A(n18), .ZN(c2_w0) );
  OAI21_X1 u2_95 ( .B1(n35), .B2(n23), .A(c2_w0), .ZN(c2_w1) );
  INV_X1 u2_96 ( .A(n15), .ZN(c2_w2) );
  INV_X1 u2_97 ( .A(n23), .ZN(c2_w3) );
  NAND2_X1 u2_98 ( .A1(c2_w2), .A2(c2_w3), .ZN(c2_w4) );
  INV_X1 u2_99 ( .A(n12), .ZN(c2_w5) );
  OAI21_X1 u2_100 ( .B1(c2_w2), .B2(c2_w5), .A(n35), .ZN(c2_w6) );
  OAI21_X1 u2_101 ( .B1(n31), .B2(n27), .A(n29), .ZN(c2_w7) );
  INV_X1 u2_102 ( .A(c2_w7), .ZN(c2_w8) );
  INV_X1 u2_103 ( .A(n9), .ZN(c2_w9) );
  INV_X1 u2_104 ( .A(n21), .ZN(c2_w10) );
  OAI21_X1 u2_105 ( .B1(c2_w9), .B2(c2_w10), .A(n29), .ZN(c2_w11) );
  OAI21_X1 u2_106 ( .B1(n27), .B2(n35), .A(n29), .ZN(c2_w12) );
  OAI21_X1 u2_107 ( .B1(n25), .B2(n31), .A(n29), .ZN(c2_w13) );
  INV_X1 u2_108 ( .A(c2_w13), .ZN(c2_w14) );
  INV_X1 u2_109 ( .A(n6), .ZN(c2_w15) );
  OAI21_X1 u2_110 ( .B1(n33), .B2(n23), .A(c2_w15), .ZN(c2_w16) );
  OAI21_X1 u2_111 ( .B1(c2_w10), .B2(c2_w10), .A(c2_w9), .ZN(c2_w17) );
  OAI21_X1 u2_112 ( .B1(n29), .B2(n31), .A(n25), .ZN(c2_w18) );
  OAI21_X1 u2_113 ( .B1(c2_w0), .B2(c2_w0), .A(c2_w0), .ZN(c2_w19) );
  OAI21_X1 u2_114 ( .B1(c2_w5), .B2(n33), .A(n27), .ZN(c2_w20) );
  NAND2_X1 u2_115 ( .A1(c2_w15), .A2(c2_w10), .ZN(c2_w21) );
  NAND2_X1 u2_116 ( .A1(c2_w15), .A2(n23), .ZN(c2_w22) );
  OAI21_X1 u2_117 ( .B1(c2_w9), .B2(n25), .A(c2_w2), .ZN(c2_w23) );
  OAI21_X1 u2_118 ( .B1(c2_w15), .B2(n23), .A(n29), .ZN(c2_w24) );
  OAI21_X1 u2_119 ( .B1(c2_w5), .B2(n27), .A(n35), .ZN(c2_w25) );
  NAND2_X1 u2_120 ( .A1(c2_w10), .A2(n23), .ZN(c2_w26) );
  OAI21_X1 u2_121 ( .B1(n27), .B2(n35), .A(n23), .ZN(c2_w27) );
  INV_X1 u2_122 ( .A(c2_w27), .ZN(c2_w28) );
  OAI21_X1 u2_123 ( .B1(n27), .B2(n25), .A(c2_w0), .ZN(c2_w29) );
  OAI21_X1 u2_124 ( .B1(c2_w2), .B2(n27), .A(c2_w10), .ZN(c2_w30) );
  OAI21_X1 u2_125 ( .B1(c2_w3), .B2(n29), .A(n33), .ZN(c2_w31) );
  OAI21_X1 u2_126 ( .B1(c2_w15), .B2(n29), .A(c2_w2), .ZN(c2_w32) );
  OAI21_X1 u2_127 ( .B1(c2_w5), .B2(n29), .A(n31), .ZN(c2_w33) );
  INV_X1 u2_128 ( .A(c2_w1), .ZN(c2_w34) );
  OAI21_X1 u2_129 ( .B1(c2_w4), .B2(c2_w6), .A(c2_w8), .ZN(c2_w35) );
  OAI21_X1 u2_130 ( .B1(c2_w11), .B2(c2_w12), .A(c2_w14), .ZN(c2_w36) );
  OAI21_X1 u2_131 ( .B1(c2_w16), .B2(c2_w17), .A(c2_w18), .ZN(c2_w37) );
  OAI21_X1 u2_132 ( .B1(c2_w10), .B2(c2_w19), .A(c2_w20), .ZN(c2_w38) );
  OAI21_X1 u2_133 ( .B1(c2_w21), .B2(c2_w22), .A(c2_w23), .ZN(c2_w39) );
  OAI21_X1 u2_134 ( .B1(c2_w24), .B2(c2_w25), .A(c2_w26), .ZN(c2_w40) );
  OAI21_X1 u2_135 ( .B1(c2_w28), .B2(c2_w29), .A(c2_w30), .ZN(c2_w41) );
  OAI21_X1 u2_136 ( .B1(c2_w31), .B2(c2_w32), .A(c2_w33), .ZN(c2_w42) );
  OAI21_X1 u2_137 ( .B1(c2_w34), .B2(c2_w35), .A(c2_w36), .ZN(c2_w43) );
  OAI21_X1 u2_138 ( .B1(c2_w37), .B2(c2_w38), .A(c2_w39), .ZN(c2_w44) );
  OAI21_X1 u2_139 ( .B1(c2_w40), .B2(c2_w41), .A(c2_w42), .ZN(c2_w45) );
  INV_X1 u3_141 ( .A(n12), .ZN(c3_w0) );
  OAI21_X1 u3_142 ( .B1(n25), .B2(n35), .A(c3_w0), .ZN(c3_w1) );
  INV_X1 u3_143 ( .A(n9), .ZN(c3_w2) );
  INV_X1 u3_144 ( .A(n35), .ZN(c3_w3) );
  NAND2_X1 u3_145 ( .A1(c3_w2), .A2(c3_w3), .ZN(c3_w4) );
  INV_X1 u3_146 ( .A(n6), .ZN(c3_w5) );
  OAI21_X1 u3_147 ( .B1(c3_w2), .B2(c3_w5), .A(n25), .ZN(c3_w6) );
  OAI21_X1 u3_148 ( .B1(n33), .B2(n29), .A(n31), .ZN(c3_w7) );
  INV_X1 u3_149 ( .A(c3_w7), .ZN(c3_w8) );
  INV_X1 u3_150 ( .A(n3), .ZN(c3_w9) );
  INV_X1 u3_151 ( .A(n15), .ZN(c3_w10) );
  OAI21_X1 u3_152 ( .B1(c3_w9), .B2(c3_w10), .A(n31), .ZN(c3_w11) );
  OAI21_X1 u3_153 ( .B1(n29), .B2(n25), .A(n31), .ZN(c3_w12) );
  OAI21_X1 u3_154 ( .B1(n27), .B2(n33), .A(n31), .ZN(c3_w13) );
  INV_X1 u3_155 ( .A(c3_w13), .ZN(c3_w14) );
  INV_X1 u3_156 ( .A(n21), .ZN(c3_w15) );
  OAI21_X1 u3_157 ( .B1(n23), .B2(n35), .A(c3_w15), .ZN(c3_w16) );
  OAI21_X1 u3_158 ( .B1(c3_w10), .B2(c3_w10), .A(c3_w9), .ZN(c3_w17) );
  OAI21_X1 u3_159 ( .B1(n31), .B2(n33), .A(n27), .ZN(c3_w18) );
  OAI21_X1 u3_160 ( .B1(c3_w0), .B2(c3_w0), .A(c3_w0), .ZN(c3_w19) );
  OAI21_X1 u3_161 ( .B1(c3_w5), .B2(n23), .A(n29), .ZN(c3_w20) );
  NAND2_X1 u3_162 ( .A1(c3_w15), .A2(c3_w10), .ZN(c3_w21) );
  NAND2_X1 u3_163 ( .A1(c3_w15), .A2(n35), .ZN(c3_w22) );
  OAI21_X1 u3_164 ( .B1(c3_w9), .B2(n27), .A(c3_w2), .ZN(c3_w23) );
  OAI21_X1 u3_165 ( .B1(c3_w15), .B2(n35), .A(n31), .ZN(c3_w24) );
  OAI21_X1 u3_166 ( .B1(c3_w5), .B2(n29), .A(n25), .ZN(c3_w25) );
  NAND2_X1 u3_167 ( .A1(c3_w10), .A2(n35), .ZN(c3_w26) );
  OAI21_X1 u3_168 ( .B1(n29), .B2(n25), .A(n35), .ZN(c3_w27) );
  INV_X1 u3_169 ( .A(c3_w27), .ZN(c3_w28) );
  OAI21_X1 u3_170 ( .B1(n29), .B2(n27), .A(c3_w0), .ZN(c3_w29) );
  OAI21_X1 u3_171 ( .B1(c3_w2), .B2(n29), .A(c3_w10), .ZN(c3_w30) );
  OAI21_X1 u3_172 ( .B1(c3_w3), .B2(n31), .A(n23), .ZN(c3_w31) );
  OAI21_X1 u3_173 ( .B1(c3_w15), .B2(n31), .A(c3_w2), .ZN(c3_w32) );
  OAI21_X1 u3_174 ( .B1(c3_w5), .B2(n31), .A(n33), .ZN(c3_w33) );
  INV_X1 u3_175 ( .A(c3_w1), .ZN(c3_w34) );
  OAI21_X1 u3_176 ( .B1(c3_w4), .B2(c3_w6), .A(c3_w8), .ZN(c3_w35) );
  OAI21_X1 u3_177 ( .B1(c3_w11), .B2(c3_w12), .A(c3_w14), .ZN(c3_w36) );
  OAI21_X1 u3_178 ( .B1(c3_w16), .B2(c3_w17), .A(c3_w18), .ZN(c3_w37) );
  OAI21_X1 u3_179 ( .B1(c3_w10), .B2(c3_w19), .A(c3_w20), .ZN(c3_w38) );
  OAI21_X1 u3_180 ( .B1(c3_w21), .B2(c3_w22), .A(c3_w23), .ZN(c3_w39) );
  OAI21_X1 u3_181 ( .B1(c3_w24), .B2(c3_w25), .A(c3_w26), .ZN(c3_w40) );
  OAI21_X1 u3_182 ( .B1(c3_w28), .B2(c3_w29), .A(c3_w30), .ZN(c3_w41) );
  OAI21_X1 u3_183 ( .B1(c3_w31), .B2(c3_w32), .A(c3_w33), .ZN(c3_w42) );
  OAI21_X1 u3_184 ( .B1(c3_w34), .B2(c3_w35), .A(c3_w36), .ZN(c3_w43) );
  OAI21_X1 u3_185 ( .B1(c3_w37), .B2(c3_w38), .A(c3_w39), .ZN(c3_w44) );
  OAI21_X1 u3_186 ( .B1(c3_w40), .B2(c3_w41), .A(c3_w42), .ZN(c3_w45) );
  INV_X1 u4_188 ( .A(n6), .ZN(c4_w0) );
  OAI21_X1 u4_189 ( .B1(n27), .B2(n25), .A(c4_w0), .ZN(c4_w1) );
  INV_X1 u4_190 ( .A(n3), .ZN(c4_w2) );
  INV_X1 u4_191 ( .A(n25), .ZN(c4_w3) );
  NAND2_X1 u4_192 ( .A1(c4_w2), .A2(c4_w3), .ZN(c4_w4) );
  INV_X1 u4_193 ( .A(n21), .ZN(c4_w5) );
  OAI21_X1 u4_194 ( .B1(c4_w2), .B2(c4_w5), .A(n27), .ZN(c4_w6) );
  OAI21_X1 u4_195 ( .B1(n23), .B2(n31), .A(n33), .ZN(c4_w7) );
  INV_X1 u4_196 ( .A(c4_w7), .ZN(c4_w8) );
  INV_X1 u4_197 ( .A(n18), .ZN(c4_w9) );
  INV_X1 u4_198 ( .A(n9), .ZN(c4_w10) );
  OAI21_X1 u4_199 ( .B1(c4_w9), .B2(c4_w10), .A(n33), .ZN(c4_w11) );
  OAI21_X1 u4_200 ( .B1(n31), .B2(n27), .A(n33), .ZN(c4_w12) );
  OAI21_X1 u4_201 ( .B1(n29), .B2(n23), .A(n33), .ZN(c4_w13) );
  INV_X1 u4_202 ( .A(c4_w13), .ZN(c4_w14) );
  INV_X1 u4_203 ( .A(n15), .ZN(c4_w15) );
  OAI21_X1 u4_204 ( .B1(n35), .B2(n25), .A(c4_w15), .ZN(c4_w16) );
  OAI21_X1 u4_205 ( .B1(c4_w10), .B2(c4_w10), .A(c4_w9), .ZN(c4_w17) );
  OAI21_X1 u4_206 ( .B1(n33), .B2(n23), .A(n29), .ZN(c4_w18) );
  OAI21_X1 u4_207 ( .B1(c4_w0), .B2(c4_w0), .A(c4_w0), .ZN(c4_w19) );
  OAI21_X1 u4_208 ( .B1(c4_w5), .B2(n35), .A(n31), .ZN(c4_w20) );
  NAND2_X1 u4_209 ( .A1(c4_w15), .A2(c4_w10), .ZN(c4_w21) );
  NAND2_X1 u4_210 ( .A1(c4_w15), .A2(n25), .ZN(c4_w22) );
  OAI21_X1 u4_211 ( .B1(c4_w9), .B2(n29), .A(c4_w2), .ZN(c4_w23) );
  OAI21_X1 u4_212 ( .B1(c4_w15), .B2(n25), .A(n33), .ZN(c4_w24) );
  OAI21_X1 u4_213 ( .B1(c4_w5), .B2(n31), .A(n27), .ZN(c4_w25) );
  NAND2_X1 u4_214 ( .A1(c4_w10), .A2(n25), .ZN(c4_w26) );
  OAI21_X1 u4_215 ( .B1(n31), .B2(n27), .A(n25), .ZN(c4_w27) );
  INV_X1 u4_216 ( .A(c4_w27), .ZN(c4_w28) );
  OAI21_X1 u4_217 ( .B1(n31), .B2(n29), .A(c4_w0), .ZN(c4_w29) );
  OAI21_X1 u4_218 ( .B1(c4_w2), .B2(n31), .A(c4_w10), .ZN(c4_w30) );
  OAI21_X1 u4_219 ( .B1(c4_w3), .B2(n33), .A(n35), .ZN(c4_w31) );
  OAI21_X1 u4_220 ( .B1(c4_w15), .B2(n33), .A(c4_w2), .ZN(c4_w32) );
  OAI21_X1 u4_221 ( .B1(c4_w5), .B2(n33), .A(n23), .ZN(c4_w33) );
  INV_X1 u4_222 ( .A(c4_w1), .ZN(c4_w34) );
  OAI21_X1 u4_223 ( .B1(c4_w4), .B2(c4_w6), .A(c4_w8), .ZN(c4_w35) );
  OAI21_X1 u4_224 ( .B1(c4_w11), .B2(c4_w12), .A(c4_w14), .ZN(c4_w36) );
  OAI21_X1 u4_225 ( .B1(c4_w16), .B2(c4_w17), .A(c4_w18), .ZN(c4_w37) );
  OAI21_X1 u4_226 ( .B1(c4_w10), .B2(c4_w19), .A(c4_w20), .ZN(c4_w38) );
  OAI21_X1 u4_227 ( .B1(c4_w21), .B2(c4_w22), .A(c4_w23), .ZN(c4_w39) );
  OAI21_X1 u4_228 ( .B1(c4_w24), .B2(c4_w25), .A(c4_w26), .ZN(c4_w40) );
  OAI21_X1 u4_229 ( .B1(c4_w28), .B2(c4_w29), .A(c4_w30), .ZN(c4_w41) );
  OAI21_X1 u4_230 ( .B1(c4_w31), .B2(c4_w32), .A(c4_w33), .ZN(c4_w42) );
  OAI21_X1 u4_231 ( .B1(c4_w34), .B2(c4_w35), .A(c4_w36), .ZN(c4_w43) );
  OAI21_X1 u4_232 ( .B1(c4_w37), .B2(c4_w38), .A(c4_w39), .ZN(c4_w44) );
  OAI21_X1 u4_233 ( .B1(c4_w40), .B2(c4_w41), .A(c4_w42), .ZN(c4_w45) );
  INV_X1 u5_235 ( .A(n21), .ZN(c5_w0) );
  OAI21_X1 u5_236 ( .B1(n29), .B2(n27), .A(c5_w0), .ZN(c5_w1) );
  INV_X1 u5_237 ( .A(n18), .ZN(c5_w2) );
  INV_X1 u5_238 ( .A(n27), .ZN(c5_w3) );
  NAND2_X1 u5_239 ( .A1(c5_w2), .A2(c5_w3), .ZN(c5_w4) );
  INV_X1 u5_240 ( .A(n15), .ZN(c5_w5) );
  OAI21_X1 u5_241 ( .B1(c5_w2), .B2(c5_w5), .A(n29), .ZN(c5_w6) );
  OAI21_X1 u5_242 ( .B1(n35), .B2(n33), .A(n23), .ZN(c5_w7) );
  INV_X1 u5_243 ( .A(c5_w7), .ZN(c5_w8) );
  INV_X1 u5_244 ( .A(n12), .ZN(c5_w9) );
  INV_X1 u5_245 ( .A(n3), .ZN(c5_w10) );
  OAI21_X1 u5_246 ( .B1(c5_w9), .B2(c5_w10), .A(n23), .ZN(c5_w11) );
  OAI21_X1 u5_247 ( .B1(n33), .B2(n29), .A(n23), .ZN(c5_w12) );
  OAI21_X1 u5_248 ( .B1(n31), .B2(n35), .A(n23), .ZN(c5_w13) );
  INV_X1 u5_249 ( .A(c5_w13), .ZN(c5_w14) );
  INV_X1 u5_250 ( .A(n9), .ZN(c5_w15) );
  OAI21_X1 u5_251 ( .B1(n25), .B2(n27), .A(c5_w15), .ZN(c5_w16) );
  OAI21_X1 u5_252 ( .B1(c5_w10), .B2(c5_w10), .A(c5_w9), .ZN(c5_w17) );
  OAI21_X1 u5_253 ( .B1(n23), .B2(n35), .A(n31), .ZN(c5_w18) );
  OAI21_X1 u5_254 ( .B1(c5_w0), .B2(c5_w0), .A(c5_w0), .ZN(c5_w19) );
  OAI21_X1 u5_255 ( .B1(c5_w5), .B2(n25), .A(n33), .ZN(c5_w20) );
  NAND2_X1 u5_256 ( .A1(c5_w15), .A2(c5_w10), .ZN(c5_w21) );
  NAND2_X1 u5_257 ( .A1(c5_w15), .A2(n27), .ZN(c5_w22) );
  OAI21_X1 u5_258 ( .B1(c5_w9), .B2(n31), .A(c5_w2), .ZN(c5_w23) );
  OAI21_X1 u5_259 ( .B1(c5_w15), .B2(n27), .A(n23), .ZN(c5_w24) );
  OAI21_X1 u5_260 ( .B1(c5_w5), .B2(n33), .A(n29), .ZN(c5_w25) );
  NAND2_X1 u5_261 ( .A1(c5_w10), .A2(n27), .ZN(c5_w26) );
  OAI21_X1 u5_262 ( .B1(n33), .B2(n29), .A(n27), .ZN(c5_w27) );
  INV_X1 u5_263 ( .A(c5_w27), .ZN(c5_w28) );
  OAI21_X1 u5_264 ( .B1(n33), .B2(n31), .A(c5_w0), .ZN(c5_w29) );
  OAI21_X1 u5_265 ( .B1(c5_w2), .B2(n33), .A(c5_w10), .ZN(c5_w30) );
  OAI21_X1 u5_266 ( .B1(c5_w3), .B2(n23), .A(n25), .ZN(c5_w31) );
  OAI21_X1 u5_267 ( .B1(c5_w15), .B2(n23), .A(c5_w2), .ZN(c5_w32) );
  OAI21_X1 u5_268 ( .B1(c5_w5), .B2(n23), .A(n35), .ZN(c5_w33) );
  INV_X1 u5_269 ( .A(c5_w1), .ZN(c5_w34) );
  OAI21_X1 u5_270 ( .B1(c5_w4), .B2(c5_w6), .A(c5_w8), .ZN(c5_w35) );
  OAI21_X1 u5_271 ( .B1(c5_w11), .B2(c5_w12), .A(c5_w14), .ZN(c5_w36) );
  OAI21_X1 u5_272 ( .B1(c5_w16), .B2(c5_w17), .A(c5_w18), .ZN(c5_w37) );
  OAI21_X1 u5_273 ( .B1(c5_w10), .B2(c5_w19), .A(c5_w20), .ZN(c5_w38) );
  OAI21_X1 u5_274 ( .B1(c5_w21), .B2(c5_w22), .A(c5_w23), .ZN(c5_w39) );
  OAI21_X1 u5_275 ( .B1(c5_w24), .B2(c5_w25), .A(c5_w26), .ZN(c5_w40) );
  OAI21_X1 u5_276 ( .B1(c5_w28), .B2(c5_w29), .A(c5_w30), .ZN(c5_w41) );
  OAI21_X1 u5_277 ( .B1(c5_w31), .B2(c5_w32), .A(c5_w33), .ZN(c5_w42) );
  OAI21_X1 u5_278 ( .B1(c5_w34), .B2(c5_w35), .A(c5_w36), .ZN(c5_w43) );
  OAI21_X1 u5_279 ( .B1(c5_w37), .B2(c5_w38), .A(c5_w39), .ZN(c5_w44) );
  OAI21_X1 u5_280 ( .B1(c5_w40), .B2(c5_w41), .A(c5_w42), .ZN(c5_w45) );
  INV_X1 u6_282 ( .A(n15), .ZN(c6_w0) );
  OAI21_X1 u6_283 ( .B1(n31), .B2(n29), .A(c6_w0), .ZN(c6_w1) );
  INV_X1 u6_284 ( .A(n12), .ZN(c6_w2) );
  INV_X1 u6_285 ( .A(n29), .ZN(c6_w3) );
  NAND2_X1 u6_286 ( .A1(c6_w2), .A2(c6_w3), .ZN(c6_w4) );
  INV_X1 u6_287 ( .A(n9), .ZN(c6_w5) );
  OAI21_X1 u6_288 ( .B1(c6_w2), .B2(c6_w5), .A(n31), .ZN(c6_w6) );
  OAI21_X1 u6_289 ( .B1(n25), .B2(n23), .A(n35), .ZN(c6_w7) );
  INV_X1 u6_290 ( .A(c6_w7), .ZN(c6_w8) );
  INV_X1 u6_291 ( .A(n6), .ZN(c6_w9) );
  INV_X1 u6_292 ( .A(n18), .ZN(c6_w10) );
  OAI21_X1 u6_293 ( .B1(c6_w9), .B2(c6_w10), .A(n35), .ZN(c6_w11) );
  OAI21_X1 u6_294 ( .B1(n23), .B2(n31), .A(n35), .ZN(c6_w12) );
  OAI21_X1 u6_295 ( .B1(n33), .B2(n25), .A(n35), .ZN(c6_w13) );
  INV_X1 u6_296 ( .A(c6_w13), .ZN(c6_w14) );
  INV_X1 u6_297 ( .A(n3), .ZN(c6_w15) );
  OAI21_X1 u6_298 ( .B1(n27), .B2(n29), .A(c6_w15), .ZN(c6_w16) );
  OAI21_X1 u6_299 ( .B1(c6_w10), .B2(c6_w10), .A(c6_w9), .ZN(c6_w17) );
  OAI21_X1 u6_300 ( .B1(n35), .B2(n25), .A(n33), .ZN(c6_w18) );
  OAI21_X1 u6_301 ( .B1(c6_w0), .B2(c6_w0), .A(c6_w0), .ZN(c6_w19) );
  OAI21_X1 u6_302 ( .B1(c6_w5), .B2(n27), .A(n23), .ZN(c6_w20) );
  NAND2_X1 u6_303 ( .A1(c6_w15), .A2(c6_w10), .ZN(c6_w21) );
  NAND2_X1 u6_304 ( .A1(c6_w15), .A2(n29), .ZN(c6_w22) );
  OAI21_X1 u6_305 ( .B1(c6_w9), .B2(n33), .A(c6_w2), .ZN(c6_w23) );
  OAI21_X1 u6_306 ( .B1(c6_w15), .B2(n29), .A(n35), .ZN(c6_w24) );
  OAI21_X1 u6_307 ( .B1(c6_w5), .B2(n23), .A(n31), .ZN(c6_w25) );
  NAND2_X1 u6_308 ( .A1(c6_w10), .A2(n29), .ZN(c6_w26) );
  OAI21_X1 u6_309 ( .B1(n23), .B2(n31), .A(n29), .ZN(c6_w27) );
  INV_X1 u6_310 ( .A(c6_w27), .ZN(c6_w28) );
  OAI21_X1 u6_311 ( .B1(n23), .B2(n33), .A(c6_w0), .ZN(c6_w29) );
  OAI21_X1 u6_312 ( .B1(c6_w2), .B2(n23), .A(c6_w10), .ZN(c6_w30) );
  OAI21_X1 u6_313 ( .B1(c6_w3), .B2(n35), .A(n27), .ZN(c6_w31) );
  OAI21_X1 u6_314 ( .B1(c6_w15), .B2(n35), .A(c6_w2), .ZN(c6_w32) );
  OAI21_X1 u6_315 ( .B1(c6_w5), .B2(n35), .A(n25), .ZN(c6_w33) );
  INV_X1 u6_316 ( .A(c6_w1), .ZN(c6_w34) );
  OAI21_X1 u6_317 ( .B1(c6_w4), .B2(c6_w6), .A(c6_w8), .ZN(c6_w35) );
  OAI21_X1 u6_318 ( .B1(c6_w11), .B2(c6_w12), .A(c6_w14), .ZN(c6_w36) );
  OAI21_X1 u6_319 ( .B1(c6_w16), .B2(c6_w17), .A(c6_w18), .ZN(c6_w37) );
  OAI21_X1 u6_320 ( .B1(c6_w10), .B2(c6_w19), .A(c6_w20), .ZN(c6_w38) );
  OAI21_X1 u6_321 ( .B1(c6_w21), .B2(c6_w22), .A(c6_w23), .ZN(c6_w39) );
  OAI21_X1 u6_322 ( .B1(c6_w24), .B2(c6_w25), .A(c6_w26), .ZN(c6_w40) );
  OAI21_X1 u6_323 ( .B1(c6_w28), .B2(c6_w29), .A(c6_w30), .ZN(c6_w41) );
  OAI21_X1 u6_324 ( .B1(c6_w31), .B2(c6_w32), .A(c6_w33), .ZN(c6_w42) );
  OAI21_X1 u6_325 ( .B1(c6_w34), .B2(c6_w35), .A(c6_w36), .ZN(c6_w43) );
  OAI21_X1 u6_326 ( .B1(c6_w37), .B2(c6_w38), .A(c6_w39), .ZN(c6_w44) );
  OAI21_X1 u6_327 ( .B1(c6_w40), .B2(c6_w41), .A(c6_w42), .ZN(c6_w45) );
  OAI21_X2 u6_328 ( .B1(c6_w43), .B2(c6_w44), .A(c6_w45), .ZN(c6_w46) );
  OAI21_X2 u5_281 ( .B1(c5_w43), .B2(c5_w44), .A(c5_w45), .ZN(c5_w46) );
  OAI21_X2 u4_234 ( .B1(c4_w43), .B2(c4_w44), .A(c4_w45), .ZN(c4_w46) );
  OAI21_X2 u3_187 ( .B1(c3_w43), .B2(c3_w44), .A(c3_w45), .ZN(c3_w46) );
  OAI21_X2 u2_140 ( .B1(c2_w43), .B2(c2_w44), .A(c2_w45), .ZN(c2_w46) );
  OAI21_X2 u1_93 ( .B1(c1_w43), .B2(c1_w44), .A(c1_w45), .ZN(c1_w46) );
  OAI21_X2 u0_46 ( .B1(c0_w43), .B2(c0_w44), .A(c0_w45), .ZN(c0_w46) );
  INV_X2 U1 ( .A(x[5]), .ZN(n1) );
  INV_X2 U2 ( .A(n1), .ZN(n2) );
  INV_X2 U3 ( .A(n1), .ZN(n3) );
  INV_X2 U4 ( .A(x[1]), .ZN(n4) );
  INV_X2 U5 ( .A(n4), .ZN(n5) );
  INV_X2 U6 ( .A(n4), .ZN(n6) );
  INV_X2 U7 ( .A(x[4]), .ZN(n7) );
  INV_X2 U8 ( .A(n7), .ZN(n8) );
  INV_X2 U9 ( .A(n7), .ZN(n9) );
  INV_X2 U10 ( .A(x[0]), .ZN(n10) );
  INV_X2 U11 ( .A(n10), .ZN(n11) );
  INV_X2 U12 ( .A(n10), .ZN(n12) );
  INV_X2 U13 ( .A(x[3]), .ZN(n13) );
  INV_X2 U14 ( .A(n13), .ZN(n14) );
  INV_X2 U15 ( .A(n13), .ZN(n15) );
  INV_X2 U16 ( .A(x[6]), .ZN(n16) );
  INV_X2 U17 ( .A(n16), .ZN(n17) );
  INV_X2 U18 ( .A(n16), .ZN(n18) );
  INV_X2 U19 ( .A(x[2]), .ZN(n19) );
  INV_X2 U20 ( .A(n19), .ZN(n20) );
  INV_X2 U21 ( .A(n19), .ZN(n21) );
  INV_X4 U22 ( .A(n2), .ZN(n22) );
  INV_X16 U23 ( .A(n22), .ZN(n23) );
  INV_X4 U24 ( .A(n11), .ZN(n24) );
  INV_X16 U25 ( .A(n24), .ZN(n25) );
  INV_X4 U26 ( .A(n5), .ZN(n26) );
  INV_X16 U27 ( .A(n26), .ZN(n27) );
  INV_X4 U28 ( .A(n20), .ZN(n28) );
  INV_X16 U29 ( .A(n28), .ZN(n29) );
  INV_X4 U30 ( .A(n14), .ZN(n30) );
  INV_X16 U31 ( .A(n30), .ZN(n31) );
  INV_X4 U32 ( .A(n8), .ZN(n32) );
  INV_X16 U33 ( .A(n32), .ZN(n33) );
  INV_X4 U34 ( .A(n17), .ZN(n34) );
  INV_X16 U35 ( .A(n34), .ZN(n35) );
endmodule

