ENTRY(_start)

SECTIONS {
    . = 0x80000000;
    
    .text : {
        *(.text.start)
        *(.text*)
    }
    
    .rodata : {
        *(.rodata*)
    }
    
    .data : {
        _data_start = .;
        *(.data*)
        _data_end = .;
    }
    
    .bss : {
        _bss_start = .;
        *(.bss*)
        *(COMMON)
        _bss_end = .;
    }
    
    /* Stack goes at the end */
    . = ALIGN(16);
    . = . + 0x2000;  /* 8KB stack */
    _stack_end = .;
}