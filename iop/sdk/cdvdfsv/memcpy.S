/* optimized_memcpy(dst, src, n): Sony's handwritten word copy, linked into the module as its own object.
   Kept as assembly: it uses $at as a scratch register, a raw `div` without the divide-by-zero trap, and
   all of $t0-$t9 in 12-word unrolled loops (one per alignment combination of dst and src), none of which
   gcc 2.8.1 produces. Returns n. */
    .text
    .set noreorder
    .set noat

    .globl optimized_memcpy
optimized_memcpy:
    srl     $7,$6,0x2
    beqz    $7,mc_5090
    or      $7,$4,$5
    andi    $7,$7,0x3
    bnez    $7,mc_4d8c
    nop
    srl     $7,$6,0x2
    li      $1,12
    div     $0,$7,$1
    mflo    $7
    mfhi    $3
    beqz    $3,mc_4d14
    nop
mc_4cf4:
    lw      $2,0($5)
    addiu   $3,$3,-1
    sw      $2,0($4)
    addiu   $5,$5,4
    bnez    $3,mc_4cf4
    addiu   $4,$4,4
    beqz    $7,mc_5090
    nop
mc_4d14:
    lw      $2,0($5)
    lw      $3,4($5)
    lw      $8,8($5)
    lw      $9,12($5)
    lw      $10,16($5)
    lw      $11,20($5)
    lw      $12,24($5)
    lw      $13,28($5)
    lw      $14,32($5)
    lw      $15,36($5)
    lw      $24,40($5)
    lw      $25,44($5)
    addiu   $7,$7,-1
    sw      $2,0($4)
    sw      $3,4($4)
    sw      $8,8($4)
    sw      $9,12($4)
    sw      $10,16($4)
    sw      $11,20($4)
    sw      $12,24($4)
    sw      $13,28($4)
    sw      $14,32($4)
    sw      $15,36($4)
    sw      $24,40($4)
    sw      $25,44($4)
    addiu   $5,$5,48
    bnez    $7,mc_4d14
    addiu   $4,$4,48
    j       mc_5090
    nop
mc_4d8c:
    andi    $7,$4,0x3
    beqz    $7,mc_4ebc
    andi    $7,$5,0x3
    beqz    $7,mc_4ebc
    nop
    srl     $7,$6,0x2
    li      $1,12
    div     $0,$7,$1
    mflo    $7
    mfhi    $3
    beqz    $3,mc_4de4
    nop
mc_4dbc:
    lwl     $2,3($5)
    lwr     $2,0($5)
    addiu   $3,$3,-1
    swl     $2,3($4)
    swr     $2,0($4)
    addiu   $5,$5,4
    bnez    $3,mc_4dbc
    addiu   $4,$4,4
    beqz    $7,mc_5090
    nop
mc_4de4:
    lwl     $2,3($5)
    lwr     $2,0($5)
    lwl     $3,7($5)
    lwr     $3,4($5)
    lwl     $8,11($5)
    lwr     $8,8($5)
    lwl     $9,15($5)
    lwr     $9,12($5)
    lwl     $10,19($5)
    lwr     $10,16($5)
    lwl     $11,23($5)
    lwr     $11,20($5)
    lwl     $12,27($5)
    lwr     $12,24($5)
    lwl     $13,31($5)
    lwr     $13,28($5)
    lwl     $14,35($5)
    lwr     $14,32($5)
    lwl     $15,39($5)
    lwr     $15,36($5)
    lwl     $24,43($5)
    lwr     $24,40($5)
    lwl     $25,47($5)
    lwr     $25,44($5)
    addiu   $7,$7,-1
    swl     $2,3($4)
    swr     $2,0($4)
    swl     $3,7($4)
    swr     $3,4($4)
    swl     $8,11($4)
    swr     $8,8($4)
    swl     $9,15($4)
    swr     $9,12($4)
    swl     $10,19($4)
    swr     $10,16($4)
    swl     $11,23($4)
    swr     $11,20($4)
    swl     $12,27($4)
    swr     $12,24($4)
    swl     $13,31($4)
    swr     $13,28($4)
    swl     $14,35($4)
    swr     $14,32($4)
    swl     $15,39($4)
    swr     $15,36($4)
    swl     $24,43($4)
    swr     $24,40($4)
    swl     $25,47($4)
    swr     $25,44($4)
    addiu   $5,$5,48
    bnez    $7,mc_4de4
    addiu   $4,$4,48
    j       mc_5090
    nop
mc_4ebc:
    andi    $7,$4,0x3
    beqz    $7,mc_4fb0
    nop
    srl     $7,$6,0x2
    li      $1,12
    div     $0,$7,$1
    mflo    $7
    mfhi    $3
    beqz    $3,mc_4f08
    nop
mc_4ee4:
    lw      $2,0($5)
    addiu   $3,$3,-1
    swl     $2,3($4)
    swr     $2,0($4)
    addiu   $5,$5,4
    bnez    $3,mc_4ee4
    addiu   $4,$4,4
    beqz    $7,mc_5090
    nop
mc_4f08:
    lw      $2,0($5)
    lw      $3,4($5)
    lw      $8,8($5)
    lw      $9,12($5)
    lw      $10,16($5)
    lw      $11,20($5)
    lw      $12,24($5)
    lw      $13,28($5)
    lw      $14,32($5)
    lw      $15,36($5)
    lw      $24,40($5)
    lw      $25,44($5)
    addiu   $7,$7,-1
    swl     $2,3($4)
    swr     $2,0($4)
    swl     $3,7($4)
    swr     $3,4($4)
    swl     $8,11($4)
    swr     $8,8($4)
    swl     $9,15($4)
    swr     $9,12($4)
    swl     $10,19($4)
    swr     $10,16($4)
    swl     $11,23($4)
    swr     $11,20($4)
    swl     $12,27($4)
    swr     $12,24($4)
    swl     $13,31($4)
    swr     $13,28($4)
    swl     $14,35($4)
    swr     $14,32($4)
    swl     $15,39($4)
    swr     $15,36($4)
    swl     $24,43($4)
    swr     $24,40($4)
    swl     $25,47($4)
    swr     $25,44($4)
    addiu   $5,$5,48
    bnez    $7,mc_4f08
    addiu   $4,$4,48
    j       mc_5090
    nop
mc_4fb0:
    srl     $7,$6,0x2
    li      $1,12
    div     $0,$7,$1
    mflo    $7
    mfhi    $3
    beqz    $3,mc_4ff0
    nop
mc_4fcc:
    lwl     $2,3($5)
    lwr     $2,0($5)
    addiu   $3,$3,-1
    sw      $2,0($4)
    addiu   $5,$5,4
    bnez    $3,mc_4fcc
    addiu   $4,$4,4
    beqz    $7,mc_5090
    nop
mc_4ff0:
    lwl     $2,3($5)
    lwr     $2,0($5)
    lwl     $3,7($5)
    lwr     $3,4($5)
    lwl     $8,11($5)
    lwr     $8,8($5)
    lwl     $9,15($5)
    lwr     $9,12($5)
    lwl     $10,19($5)
    lwr     $10,16($5)
    lwl     $11,23($5)
    lwr     $11,20($5)
    lwl     $12,27($5)
    lwr     $12,24($5)
    lwl     $13,31($5)
    lwr     $13,28($5)
    lwl     $14,35($5)
    lwr     $14,32($5)
    lwl     $15,39($5)
    lwr     $15,36($5)
    lwl     $24,43($5)
    lwr     $24,40($5)
    lwl     $25,47($5)
    lwr     $25,44($5)
    addiu   $7,$7,-1
    sw      $2,0($4)
    sw      $3,4($4)
    sw      $8,8($4)
    sw      $9,12($4)
    sw      $10,16($4)
    sw      $11,20($4)
    sw      $12,24($4)
    sw      $13,28($4)
    sw      $14,32($4)
    sw      $15,36($4)
    sw      $24,40($4)
    sw      $25,44($4)
    addiu   $5,$5,48
    bnez    $7,mc_4ff0
    addiu   $4,$4,48
mc_5090:
    andi    $3,$6,0x3
    beqz    $3,mc_50b4
    nop
mc_509c:
    lb      $2,0($5)
    addiu   $3,$3,-1
    sb      $2,0($4)
    addiu   $5,$5,1
    bnez    $3,mc_509c
    addiu   $4,$4,1
mc_50b4:
    move    $2,$6
    jr      $31
    nop
