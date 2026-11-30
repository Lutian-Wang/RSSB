`timescale 1ns/1ps
module tb;
  reg [7:0] x;
  wire [7:0] y;
  reg [7:0] expected[0:255];
  reg [8*256-1:0] lut;
  integer i;
  `DUT dut(.x(x), .y(y));
  initial begin
    if (!$value$plusargs("lut=%s", lut)) $fatal(1, "missing truth table");
    $readmemh(lut, expected);
    for (i=0; i<256; i=i+1) begin
      x = i;
      #1;
      if (y !== expected[i])
        $fatal(1, "x=%02x y=%02x expected=%02x", x,y,expected[i]);
    end
    $display("PASS 256/256");
    $finish;
  end
endmodule
