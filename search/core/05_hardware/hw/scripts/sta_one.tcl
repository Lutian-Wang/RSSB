# OpenSTA: static timing of one S-box netlist exactly as generated (no resynthesis, no buffering).
# env: LIB (NanGate typical .lib), V (verilog file), TOP (module name), DRIVE (driving cell, default INV_X1),
#      LOAD (output load in the library's capacitance unit; default = 4 x input cap of INV_X1/A, read from the .lib)
read_liberty $::env(LIB)
read_verilog $::env(V)
link_design $::env(TOP)
set drive [expr {[info exists ::env(DRIVE)] ? $::env(DRIVE) : "INV_X1"}]
create_clock -name vclk -period 100
set_input_delay 0 -clock vclk [all_inputs]
set_output_delay 0 -clock vclk [all_outputs]
set_driving_cell -lib_cell $drive -pin ZN [all_inputs]
if {[info exists ::env(LOAD)]} { set load $::env(LOAD) } else {
  set load [expr {4.0 * [get_property [get_lib_pins */INV_X1/A] capacitance]}] }
set_load $load [all_outputs]
puts "TOP=$::env(TOP) drive=$drive load=$load"
report_checks -path_delay max -group_count 1 -fields {fanout cap slew input_pins} -digits 3
report_checks -path_delay min -group_count 1 -digits 3
