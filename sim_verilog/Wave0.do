onerror resume
wave tags  sim
wave update off
wave zoom range 0 1
wave group testbench -backgroundcolor #004466
wave add -group testbench testbench.clk -tag sim -radix hexadecimal
wave add -group testbench testbench.resetn -tag sim -radix hexadecimal
wave add -group testbench testbench.abus -tag sim -radix hexadecimal
wave add -group testbench testbench.dbusi -tag sim -radix hexadecimal
wave add -group testbench testbench.dbuso -tag sim -radix hexadecimal
wave add -group testbench testbench.wrn -tag sim -radix hexadecimal
wave add -group testbench testbench.rdn -tag sim -radix hexadecimal
wave add -group testbench testbench.bseln -tag sim -radix hexadecimal
wave add -group testbench testbench.csin -tag sim -radix hexadecimal
wave add -group testbench testbench.test_ok -tag sim -radix hexadecimal
wave add -group testbench testbench.test_fail -tag sim -radix hexadecimal
wave insertion [expr [wave index insertpoint] + 1]
wave update on
wave top 0
