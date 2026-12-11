/* setjmp/longjmp: handwritten (they save and restore the callee-saved registers, sp, gp and ra). */
    .text
    .set noreorder

    .globl setjmp
setjmp:
    sw $31, 0($4)
    sw $28, 44($4)
    sw $29, 4($4)
    sw $30, 8($4)
    sw $16, 12($4)
    sw $17, 16($4)
    sw $18, 20($4)
    sw $19, 24($4)
    sw $20, 28($4)
    sw $21, 32($4)
    sw $22, 36($4)
    sw $23, 40($4)
    move $2, $0
    jr $31
    nop

    .globl longjmp
longjmp:
    lw $31, 0($4)
    lw $28, 44($4)
    lw $29, 4($4)
    lw $30, 8($4)
    lw $16, 12($4)
    lw $17, 16($4)
    lw $18, 20($4)
    lw $19, 24($4)
    lw $20, 28($4)
    lw $21, 32($4)
    lw $22, 36($4)
    lw $23, 40($4)
    move $2, $5
    jr $31
    nop
