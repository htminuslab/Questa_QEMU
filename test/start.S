.section .text.start
.global _start

_start:
    # Set up stack pointer
    la sp, _stack_end
    
    # Clear BSS section
    la t0, _bss_start
    la t1, _bss_end
bss_clear:
    bgeu t0, t1, bss_done
    sw zero, 0(t0)
    addi t0, t0, 4
    j bss_clear
bss_done:
    
    # Call main
    call main
    
    # Infinite loop after main returns
halt:
    j halt