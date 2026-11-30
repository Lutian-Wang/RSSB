`timescale 1ns/1ps
module tb_sbox5_du4_l16_93p188;
  reg [4:0] x; wire [4:0] y; integer i, err;
  reg [4:0] exp [0:31];
  sbox5_du4_l16_93p188 dut(.x(x), .y(y));
  initial begin
    exp[0] = 5'd25;
    exp[1] = 5'd29;
    exp[2] = 5'd24;
    exp[3] = 5'd12;
    exp[4] = 5'd17;
    exp[5] = 5'd31;
    exp[6] = 5'd16;
    exp[7] = 5'd10;
    exp[8] = 5'd21;
    exp[9] = 5'd20;
    exp[10] = 5'd28;
    exp[11] = 5'd22;
    exp[12] = 5'd5;
    exp[13] = 5'd30;
    exp[14] = 5'd8;
    exp[15] = 5'd26;
    exp[16] = 5'd9;
    exp[17] = 5'd13;
    exp[18] = 5'd19;
    exp[19] = 5'd2;
    exp[20] = 5'd4;
    exp[21] = 5'd14;
    exp[22] = 5'd23;
    exp[23] = 5'd6;
    exp[24] = 5'd1;
    exp[25] = 5'd0;
    exp[26] = 5'd27;
    exp[27] = 5'd18;
    exp[28] = 5'd7;
    exp[29] = 5'd15;
    exp[30] = 5'd11;
    exp[31] = 5'd3;
    err = 0;
    for (i = 0; i < 32; i = i + 1) begin x = i; #1;
      if (y !== exp[i]) begin err = err + 1; $display("MISMATCH x=%0d y=%0d exp=%0d", i, y, exp[i]); end
    end
    if (err == 0) $display("PASS sbox5_du4_l16_93p188"); else $display("FAIL sbox5_du4_l16_93p188: %0d errors", err);
    $finish;
  end
endmodule
