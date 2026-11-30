module tb;
  reg [7:0] x;
  wire [7:0] y;
  reg [7:0] expected [0:255];
  integer i;
  id92_6366_rot1 dut (.x(x), .y(y));
  initial begin
    $readmemh("vectors/id92_6366_rot1.hex", expected);
    for (i = 0; i < 256; i = i + 1) begin
      x = i; #1;
      if (y !== expected[i]) $fatal(1, "input %h: got %h, expected %h", x, y, expected[i]);
    end
    $display("PASS id92_6366_rot1 256/256");
    $finish;
  end
endmodule
