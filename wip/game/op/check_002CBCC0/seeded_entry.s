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

# Seed the same incoming stack bytes before either routine is called.
.globl run_seeded
run_seeded:
    addiu $t0,$sp,-1024
2:  sw $a1,0($t0)
    addiu $t0,$t0,4
    bne $t0,$sp,2b
    nop
    jr $a0
    nop

.section .original,"ax"
.incbin "/tmp/job/original.bin"
