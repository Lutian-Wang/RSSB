module tb;
  reg [7:0] x;
  wire [7:0] y;
  reg [7:0] expected [0:255];
  integer i;
  lut_r2_152652_844301 dut (.x(x), .y(y));
  initial begin
    $readmemh("vectors/r2_152652_844301.hex", expected);
    for (i = 0; i < 256; i = i + 1) begin
      x = i; #1;
      if (y !== expected[i]) $fatal(1, "input %h: got %h, expected %h", x, y, expected[i]);
    end
    $display("PASS lut_r2_152652_844301 256/256");
    $finish;
  end
endmodule
