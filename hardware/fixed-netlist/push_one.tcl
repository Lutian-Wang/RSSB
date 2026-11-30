# Push delay of one already-mapped netlist.
# MODE=size  : size_only, no new cells
# MODE=buf   : size existing cells and allow buffer insertion
source setup.tcl
file mkdir results/$TAG
read_db $LIB_DB
set_attribute [get_libs NangateOpenCellLibrary] default_wire_load ""
set_app_var auto_wire_load_selection false
read_verilog $V
current_design $TOP
link
catch {remove_wire_load_model [current_design]}
create_clock -name vclk -period 10.0
set_input_delay  0.0 -clock vclk [all_inputs]
set_output_delay 0.0 -clock vclk [all_outputs]
set_driving_cell -lib_cell INV_X1 -pin ZN [all_inputs]
set_load [expr {4.0 * [load_of NangateOpenCellLibrary/INV_X1/A]}] [all_outputs]
set_max_delay $MAXD -from [all_inputs] -to [all_outputs]
set cells [get_cells * -filter "is_hierarchical==false"]
if {$MODE eq "size"} {
  set_size_only $cells
}
compile -incremental_mapping -map_effort high
set_attribute [get_libs NangateOpenCellLibrary] default_wire_load ""
set_app_var auto_wire_load_selection false
catch {remove_wire_load_model [current_design]}
set_load [expr {4.0 * [load_of NangateOpenCellLibrary/INV_X1/A]}] [all_outputs]
update_timing
redirect -variable wlm_info {report_design -nosplit}
set fh [open results/$TAG/wlm.txt w]; puts $fh $wlm_info; close $fh
set fh [open results/$TAG/run.log w]
if {[string match "*5K_hvratio*" $wlm_info]} { puts $fh "wlm=STILL_5K" } else { puts $fh "wlm=cleared" }
puts $fh "mode=$MODE maxd=$MAXD top=$TOP"
close $fh
report_timing -max_paths 1 -significant_digits 4 -nets -transition_time -capacitance > results/$TAG/timing.rpt
report_area > results/$TAG/area.rpt
write -format verilog -hierarchy -output results/$TAG/mapped.v
exit
