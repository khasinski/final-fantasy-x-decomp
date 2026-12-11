/* Cache control: handwritten. The routines run with interrupts off from KSEG1 (uncached), isolate
   the cache through the COP0 Status register and the cache control register at 0xfffe0130, and
   save/restore two hardware registers around it. */
    .text
    .set noreorder

#define SR $12
#define REG_1450 0xbf801450
#define REG_1578 0xbf801578
#define CACHE_CTRL 0xfffe0130

    .globl FlushIcache
FlushIcache:
    mfc0 $8, SR
    nop
    la $12, 1f
    or $12, 0xa0000000
    jr $12
1:  mtc0 $0, SR
    nop
    nop
    lw $14, REG_1450
    nop
    li $15, -2
    and $9, $14, $15
    sw $9, REG_1450
    lw $0, REG_1450
    lw $15, REG_1578
    sw $0, REG_1578
    lw $0, REG_1578
    lw $13, CACHE_CTRL
    li $9, 0xc04
    sw $9, CACHE_CTRL
    li $12, 0x10000
    mtc0 $12, SR
    nop
    nop
    li $10, 0
    li $11, 0xf80
2:  sw $0, 0($10)
    sw $0, 16($10)
    sw $0, 32($10)
    sw $0, 48($10)
    sw $0, 64($10)
    sw $0, 80($10)
    sw $0, 96($10)
    sw $0, 112($10)
    bne $10, $11, 2b
    addi $10, $10, 128
    mtc0 $0, SR
    nop
    sw $13, CACHE_CTRL
    lw $0, CACHE_CTRL
    nop
    sw $15, REG_1578
    lw $0, REG_1578
    sw $14, REG_1450
    lw $0, REG_1450
    mtc0 $8, SR
    nop
    jr $31
    nop

    .globl FlushDcache
FlushDcache:
    mfc0 $8, SR
    nop
    la $12, 1f
    or $12, 0xa0000000
    jr $12
1:  mtc0 $0, SR
    nop
    nop
    lw $14, REG_1450
    nop
    li $15, -2
    and $9, $14, $15
    sw $9, REG_1450
    lw $0, REG_1450
    lw $15, REG_1578
    sw $0, REG_1578
    lw $0, REG_1578
    lw $13, CACHE_CTRL
    li $9, 0xc4
    sw $9, CACHE_CTRL
    li $12, 0x10000
    mtc0 $12, SR
    nop
    nop
    li $10, 0
    li $11, 0x380
2:  sw $0, 0($10)
    sw $0, 16($10)
    sw $0, 32($10)
    sw $0, 48($10)
    sw $0, 64($10)
    sw $0, 80($10)
    sw $0, 96($10)
    sw $0, 112($10)
    bne $10, $11, 2b
    addi $10, $10, 128
    mtc0 $0, SR
    nop
    sw $13, CACHE_CTRL
    lw $0, CACHE_CTRL
    nop
    sw $15, REG_1578
    lw $0, REG_1578
    sw $14, REG_1450
    lw $0, REG_1450
    mtc0 $8, SR
    nop
    jr $31
    nop

    .globl SetCacheCtrl
SetCacheCtrl:
    mfc0 $8, SR
    nop
    la $12, 1f
    or $12, 0xa0000000
    jr $12
1:  mtc0 $0, SR
    nop
    sw $4, CACHE_CTRL
    lw $0, CACHE_CTRL
    nop
    mtc0 $8, SR
    nop
    jr $31
    nop
