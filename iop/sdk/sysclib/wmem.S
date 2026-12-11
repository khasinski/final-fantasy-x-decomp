/* wmemcopy/wmemset: handwritten word loops, unrolled by four (temporaries $8..$12, unfilled delay slots). */
    .text
    .set noreorder

    .globl wmemcopy
wmemcopy:
    move $2, $4
    srl $6, $6, 2
    blez $6, 3f
    nop
    move $8, $0
    andi $3, $6, 3
    beqz $3, 2f
    nop
1:
    lw $9, 0($5)
    addiu $5, $5, 4
    sw $9, 0($4)
    addiu $4, $4, 4
    addiu $8, $8, 1
    bne $3, $8, 1b
    nop
    beq $8, $6, 3f
    nop
2:
    lw $9, 0($5)
    lw $10, 4($5)
    lw $11, 8($5)
    lw $12, 12($5)
    sw $9, 0($4)
    sw $10, 4($4)
    sw $11, 8($4)
    sw $12, 12($4)
    addiu $8, $8, 4
    addiu $5, $5, 16
    bne $8, $6, 2b
    addiu $4, $4, 16
3:
    jr $31
    nop

    .globl wmemset
wmemset:
    move $2, $4
    srl $6, $6, 2
    blez $6, 3f
    nop
    move $8, $0
    andi $3, $6, 3
    beqz $3, 2f
    nop
1:
    sw $5, 0($4)
    addiu $4, $4, 4
    addiu $8, $8, 1
    bne $3, $8, 1b
    nop
    beq $8, $6, 3f
    nop
2:
    sw $5, 0($4)
    sw $5, 4($4)
    sw $5, 8($4)
    sw $5, 12($4)
    addiu $8, $8, 4
    bne $8, $6, 2b
    addiu $4, $4, 16
3:
    jr $31
    nop
