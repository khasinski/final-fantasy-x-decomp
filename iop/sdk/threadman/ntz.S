/* u32 ntz(u32 bits): number of the lowest set bit, i.e. the highest non-empty ready queue priority of one word
   of the queue map. Handwritten in the original: it uses the trapping `addi`/`add`, a nibble loop that never
   terminates for 0 and a table packed into a register, none of which gcc 2.8.1 generates. */
    .text
    .set noreorder
    .set noat

    .globl ntz
ntz:
    li      $2, -4
1:
    sll     $7, $4, 28          /* lowest nibble, moved to the top */
    srl     $4, $4, 4
    beqz    $7, 1b
    addi    $2, $2, 4
    srl     $4, $7, 26          /* nibble * 4 */
    andi    $4, $4, 0x1c
    lui     $7, 0x0102          /* 0x01020103: index of the lowest bit of nibble/2, 4 bits each */
    ori     $7, $7, 0x0103
    srlv    $7, $7, $4
    andi    $7, $7, 0xf
    add     $2, $2, $7
    jr      $31
    nop
