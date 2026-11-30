# Synopsys DC alternative: timing/area/power of the netlist as generated (cells dont_touch; nothing is resynthesized).
# usage: dc_shell -f dc_one.tcl   with env LIB_DB, V, TOP
set target_library $::env(LIB_DB); set link_library "* $::env(LIB_DB)"
read_verilog $::env(V); current_design $::env(TOP); link
set_dont_touch [get_cells *]
set_driving_cell -lib_cell INV_X1 -pin ZN [all_inputs]
set_load [expr 4 * [load_of [get_lib_pins */INV_X1/A]]] [all_outputs]
set_max_delay 0 -from [all_inputs] -to [all_outputs]
report_timing -significant_digits 3 -transition_time -capacitance -nets
report_area
report_power        ;# default switching activity unless a SAIF/VCD is annotated -- state which in the paper
exit
