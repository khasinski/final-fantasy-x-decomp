ENTRY(_start)
SECTIONS {
 . = 0x100000; .start : { /tmp/job/entry.o(.text) }
 . = 0x1038f8; .stub001038F8 : { *(.stub001038F8) }
 . = 0x2da610; .stub002DA610 : { *(.stub002DA610) }
 . = 0x2db6d8; .stub002DB6D8 : { *(.stub002DB6D8) }
 . = 0x2dba28; .stub002DBA28 : { *(.stub002DBA28) }
 . = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }
 . = 0x1b00ca8; .original : { *(.original) }
 . = 0x1b05078; .stub01B05078 : { *(.stub01B05078) }
 func_001038F8 = 0x001038F8;
 func_002DA610 = 0x002DA610;
 func_002DB6D8 = 0x002DB6D8;
 func_002DBA28 = 0x002DBA28;
 func_01B05078 = 0x01B05078;
 func_01B00CA8 = 0x1b00ca8;
 original = 0x1b00ce8;
}
