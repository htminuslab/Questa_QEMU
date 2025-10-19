vlib work

# Compile
vcom -2008 -quiet ../fli/memport_fli.vhd
vcom -2008 -quiet memtest.vhd
vcom -2008 -quiet testbench.vhd

# Optimise
vopt -debug,livesim +designfile  testbench -o testbench_vopt 

# Simulate
vsim -qwavedb=+signal testbench_vopt 

set StdArithNoWarnings 1
do Wave0.do
run 4 us
