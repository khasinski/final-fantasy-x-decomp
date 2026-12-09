/* The loadcore loader identifies each library by its eight-byte name and
 * patches the jump in each import stub using the ordinal in its delay slot. */
    .text
    /* DEBT(FAKE): Explicit .set noreorder in the IOP assembly source. */
    .set noreorder
    .macro library name, major, minor
    .word 0x41e00000, 0
    .word (\major << 8) | \minor
1:  .ascii "\name"
    .org 1b + 8
    .endm

#define IMPORT_LIBRARY(name, major, minor) library name, major, minor
#define IMPORT_FUNCTION(name, ordinal)          \
    .globl imp_##name##_##ordinal;              \
    imp_##name##_##ordinal: jr $31;             \
    addiu $0, $0, ordinal
#define END_IMPORT_LIBRARY() .word 0, 0
#include "imports.inc"
    .align 4
