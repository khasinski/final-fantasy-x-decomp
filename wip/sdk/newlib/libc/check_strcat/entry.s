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

# checkedCall(fn, dst, src) returns fn(dst, src), recording all 128 bits of s0.
.globl checkedCall
checkedCall:
    addiu $sp,$sp,-32
    sq $16,0($sp)
    sq $31,16($sp)
    lui $8,%hi(sentinel)
    lq $16,%lo(sentinel)($8)
    daddu $25,$4,$0
    daddu $4,$5,$0
    jalr $25
    daddu $5,$6,$0
    lui $8,%hi(returned)
    sq $16,%lo(returned)($8)
    lq $31,16($sp)
    lq $16,0($sp)
    jr $31
    addiu $sp,$sp,32

.section .original,"ax",@progbits
.incbin "/tmp/job/original.bin"
