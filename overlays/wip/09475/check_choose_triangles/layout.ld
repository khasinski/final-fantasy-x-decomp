ENTRY(_start)
SECTIONS {
 . = 0x100000; .start : { /tmp/job/entry.o(.text) }
 . = 0x1038f8; .stub001038F8 : { *(.stub001038F8) }
 . = 0x2b3db0; .stub002B3DB0 : { *(.stub002B3DB0) }
 . = 0x2dce08; .stub002DCE08 : { *(.stub002DCE08) }
 . = 0x2dce38; .stub002DCE38 : { *(.stub002DCE38) }
 . = 0x2dd128; .stub002DD128 : { *(.stub002DD128) }
 . = 0x2dd318; .stub002DD318 : { *(.stub002DD318) }
 . = 0x2efd78; .stub002EFD78 : { *(.stub002EFD78) }
 . = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }
 . = 0x1b01938; .stub01B01938 : { *(.stub01B01938) }
 . = 0x1b02138; .stub01B02138 : { *(.stub01B02138) }
 . = 0x1b022e0; .original : { *(.original) }
 . = 0x1b039a8; .stub01B039A8 : { *(.stub01B039A8) }
 . = 0x1b03ef8; .stub01B03EF8 : { *(.stub01B03EF8) }
 . = 0x1b046e0; .stub01B046E0 : { *(.stub01B046E0) }
 . = 0x1b06ff8; .stub01B06FF8 : { *(.stub01B06FF8) }
 . = 0x1b07100; .stub01B07100 : { *(.stub01B07100) }
 func_001038F8 = 0x001038F8;
 func_002B3DB0 = 0x002B3DB0;
 func_002DCE08 = 0x002DCE08;
 func_002DCE38 = 0x002DCE38;
 func_002DD128 = 0x002DD128;
 func_002DD318 = 0x002DD318;
 func_002EFD78 = 0x002EFD78;
 func_01B01938 = 0x01B01938;
 func_01B02138 = 0x01B02138;
 func_01B039A8 = 0x01B039A8;
 func_01B03EF8 = 0x01B03EF8;
 func_01B046E0 = 0x01B046E0;
 func_01B06FF8 = 0x01B06FF8;
 func_01B07100 = 0x01B07100;
 D_01B0A068 = 0x1b0a068;
 original = 0x1b022e0;
}
