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
.section .original, "ax"
.incbin "/tmp/job/original.bin"
.section .jumpTable,"a"
.incbin "/tmp/job/table.bin"
.macro hook name,target
.section .\name,"ax"
j \target
nop
.endm
hook setup,returnRequest
hook sync,recordSync
hook send,recordSend
hook print,recordPrint
hook quit,recordExit
