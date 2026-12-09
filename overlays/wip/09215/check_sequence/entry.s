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
.section .stub01B036D0,"ax"
j hook_01B036D0
nop
.section .stub01B05980,"ax"
j hook_01B05980
nop
.section .stub01B01628,"ax"
j hook_01B01628
nop
.section .stub002DD038,"ax"
j hook_002DD038
nop
.section .stub01B03F48,"ax"
j hook_01B03F48
nop
.section .stub01B01500,"ax"
j hook_01B01500
nop
.section .stub01B02938,"ax"
j hook_01B02938
nop
.section .stub01B04D80,"ax"
j hook_01B04D80
nop
.section .stub01B044D8,"ax"
j hook_01B044D8
nop
.section .stub01B04C78,"ax"
j hook_01B04C78
nop
.section .stub01B054F0,"ax"
j hook_01B054F0
nop
.section .stub01B03010,"ax"
j hook_01B03010
nop
.section .stub01B013D8,"ax"
j hook_01B013D8
nop
