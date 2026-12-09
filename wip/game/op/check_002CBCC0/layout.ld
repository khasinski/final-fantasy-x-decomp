ENTRY(_start)
SECTIONS {
 . = 0x100000; .start : { /tmp/job/entry.o(.text) }
 . = 0x120108; .print : { *(.print) }
 . = 0x2b3778; .sync : { *(.sync) }
 . = 0x2b73d8; .setup : { *(.setup) }
 . = 0x2cbcc0; .orig : { *(.original) }
 . = 0x2dba28; .send : { *(.send) }
 . = 0x2ea328; .quit : { *(.quit) }
 . = 0x575f20; .table : { *(.jumpTable) }
 . = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }
 D_003F3900 = 0x3f3900; D_003F395C = 0x3f395c; D_004F3F80 = 0x4f3f80; D_004F43A0 = 0x4f43a0;
 D_00575EF0 = 0x575ef0; D_006F2CE0 = 0x6f2ce0; D_006F2E60 = 0x6f2e60; D_00703F20 = 0x703f20;
 func_00120108 = 0x120108; func_002B3778 = 0x2b3778; func_002B73D8 = 0x2b73d8; original = 0x2cbcc0;
 func_002DBA28 = 0x2dba28; func_002EA328 = 0x2ea328;
}
