module check_inverse;
  reg [7:0] x;
  wire [7:0] forward_y, inverse_y, inverse_after_forward, forward_after_inverse;
  reg [7:0] forward_reference [0:255];
  reg [7:0] inverse_reference [0:255];
  reg seen [0:255];
  integer i;

  `FORWARD forward_dut (.x(x), .y(forward_y));
  `INVERSE inverse_dut (.x(x), .y(inverse_y));
  `INVERSE roundtrip_f (.x(forward_y), .y(inverse_after_forward));
  `FORWARD roundtrip_i (.x(inverse_y), .y(forward_after_inverse));

  initial begin
    $readmemh("forward.hex", forward_reference);
    for (i = 0; i < 256; i = i + 1) seen[i] = 0;
    for (i = 0; i < 256; i = i + 1) begin
      if ((^forward_reference[i]) === 1'bx || seen[forward_reference[i]])
        $fatal(1, "Invalid forward permutation at entry %0d", i);
      seen[forward_reference[i]] = 1;
      inverse_reference[forward_reference[i]] = i;
    end
    for (i = 0; i < 256; i = i + 1) begin
      x = i;
      #1;
      if (forward_y !== forward_reference[i] || inverse_y !== inverse_reference[i] ||
          inverse_after_forward !== x || forward_after_inverse !== x)
        $fatal(1, "Mismatch at %0d: S=%h inverse=%h inverse(S)=%h S(inverse)=%h",
               i, forward_y, inverse_y, inverse_after_forward, forward_after_inverse);
    end
    $display("PASS 256/256 forward, 256/256 inverse, 256/256 inverse after forward, 256/256 forward after inverse");
    $finish;
  end
endmodule

