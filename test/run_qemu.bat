@echo Make sure QEMU for 32bits risc-v is in your search path
qemu-system-riscv32.exe -machine virt -nographic -gdb tcp::1234 -S -bios none -kernel test.elf