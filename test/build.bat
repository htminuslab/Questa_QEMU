@ECHO OFF

@REM Compile startup
riscv-none-embed-gcc -march=rv32i -mabi=ilp32 -c start.S -o start.o

@REM Compile main program  
riscv-none-embed-gcc -march=rv32i -mabi=ilp32 -O0 -c test.c -o test.o

@REM Link together
riscv-none-embed-gcc -march=rv32i -mabi=ilp32 -nostdlib -T link.ld start.o test.o -o test.elf

@REM Verify the result
riscv-none-embed-objdump -d test.elf 
@REM | head -50

del *.o
