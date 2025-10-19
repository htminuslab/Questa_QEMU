vlib work

# Compile
vcom -2008 -quiet ../fli/memport_fli.vhd
vcom -2008 -quiet memtest.vhd
vcom -2008 -quiet testbench.vhd

vsim -quiet testbench 
set StdArithNoWarnings 1
#do wave.do
#run 1600 ns
run -all
quit -f

