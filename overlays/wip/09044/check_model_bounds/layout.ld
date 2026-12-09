ENTRY(_start)
SECTIONS {
    . = 0x100000; .start : { /tmp/job/entry.o(.text) }
    . = 0x2B56D8; .multiply : { *(.multiply) }
    . = 0x800000; .text : { *(.text*) }
    .rodata : { *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }
    . = 0x1B02F68; .original : { *(.original) }
    original = 0x1B02F68;
    func_002B56D8 = 0x2B56D8;
}
