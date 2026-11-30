// Functional models of the nine NanGate 45 nm cells used by this package.
// Pin functions are the ones in NangateOpenCellLibrary_typical.lib.
`timescale 1ns/1ps
module INV_X1 (input A, output ZN);
  assign ZN = ~A;
endmodule
module NAND2_X1 (input A1, A2, output ZN);
  assign ZN = ~(A1 & A2);
endmodule
module NAND3_X1 (input A1, A2, A3, output ZN);
  assign ZN = ~(A1 & A2 & A3);
endmodule
module NAND4_X1 (input A1, A2, A3, A4, output ZN);
  assign ZN = ~(A1 & A2 & A3 & A4);
endmodule
module NOR2_X1 (input A1, A2, output ZN);
  assign ZN = ~(A1 | A2);
endmodule
module NOR3_X1 (input A1, A2, A3, output ZN);
  assign ZN = ~(A1 | A2 | A3);
endmodule
module NOR4_X1 (input A1, A2, A3, A4, output ZN);
  assign ZN = ~(A1 | A2 | A3 | A4);
endmodule
module AND2_X1 (input A1, A2, output ZN);
  assign ZN = A1 & A2;
endmodule
module OAI21_X1 (input A, B1, B2, output ZN);
  assign ZN = ~(A & (B1 | B2));
endmodule
module OAI22_X1 (input A1, A2, B1, B2, output ZN);
  assign ZN = ~((A1 | A2) & (B1 | B2));
endmodule
module XOR2_X1 (input A, B, output Z);
  assign Z = A ^ B;
endmodule
