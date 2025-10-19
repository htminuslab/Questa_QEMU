vlib work

# Compile
vcom -2008 -quiet ../fli/memport_fli.vhd
vlog -quiet memtest.sv
vlog -quiet testbench.sv

vsim -quiet testbench 
set StdArithNoWarnings 1
#do wave.do
#run 1600 ns
run -all
quit -f

