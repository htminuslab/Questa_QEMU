vlib work

# Compile
vcom -2008 -quiet ../fli/memport_fli.vhd
vlog -quiet memtest.sv
vlog -quiet testbench.sv

# Optimise
vopt -debug,livesim +designfile  testbench -o testbench_vopt 

# Simulate
vsim -qwavedb=+signal testbench_vopt 

set StdArithNoWarnings 1
do Wave0.do
#run -all
run 4 us
