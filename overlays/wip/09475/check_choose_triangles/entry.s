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
.section .stub002B3DB0,"ax"
j hook_002B3DB0
nop
.section .stub002DCE08,"ax"
j hook_002DCE08
nop
.section .stub002DCE38,"ax"
j hook_002DCE38
nop
.section .stub002DD128,"ax"
j hook_002DD128
nop
.section .stub002DD318,"ax"
j hook_002DD318
nop
.section .stub002EFD78,"ax"
j hook_002EFD78
nop
.section .stub01B01938,"ax"
j hook_01B01938
nop
.section .stub01B02138,"ax"
j hook_01B02138
nop
.section .stub01B039A8,"ax"
j hook_01B039A8
nop
.section .stub01B03EF8,"ax"
j hook_01B03EF8
nop
.section .stub01B046E0,"ax"
j hook_01B046E0
nop
.section .stub01B06FF8,"ax"
j hook_01B06FF8
nop
.section .stub01B07100,"ax"
j hook_01B07100
nop
