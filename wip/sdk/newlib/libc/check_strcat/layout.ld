ENTRY(_start)
SECTIONS {
 . = 0x100000; .start : { /tmp/job/entry.o(.text) }
 . = 0x2f032c; .orig : { *(.original) }
 . = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }
 original = ABSOLUTE(0x2f032c);
 func_002F072C = ABSOLUTE(0x2f072c);
}
