/* DEBT(FAKE): Explicit .set noreorder in the EE comparison harness. */
.set noreorder
.text
.globl _start
_start:
    lui $sp,0x1fe
    jal runTests
    nop
1:  b 1b
    nop
.balign 8
multiply:
    .incbin "/tmp/job/multiply.bin"
.section .multiply,"ax"
    j multiply
    nop
.section .original,"ax"
    .incbin "/tmp/job/original.bin"
