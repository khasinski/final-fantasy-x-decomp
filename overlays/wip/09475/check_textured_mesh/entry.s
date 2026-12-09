/* DEBT(FAKE): Explicit .set noreorder in the EE comparison harness. */
.set noreorder
.text
.globl _start
_start:
lui $sp,0x1fe
jal runTests
nop
1: b 1b
nop
.section .original,"ax"
.incbin "/tmp/job/original.bin"
.section .stub001038F8,"ax"
j hook_001038F8
nop
.section .stub002DA610,"ax"
j hook_002DA610
nop
.section .stub002DB6D8,"ax"
j hook_002DB6D8
nop
.section .stub002DBA28,"ax"
j hook_002DBA28
nop
.section .stub01B05078,"ax"
j hook_01B05078
nop
