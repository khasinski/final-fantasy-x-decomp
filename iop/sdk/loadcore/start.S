/* Module entry: handwritten. LOADCORE is entered by the boot loader without a stack;
   the stub disables interrupts (COP0 Status), puts the stack 64 bytes under the top of RAM
   (the boot parameters start with the RAM size in megabytes), loads gp and enters C. */
    .text
    .set noreorder

    .globl _start
_start:
    mtc0 $0, $12
    lw $2, 0($4)
    nop
    sll $29, $2, 20
    addiu $29, $29, -64
    move $30, $29
    lui $28, %hi(_gp)
    j loadcore_main
    addiu $28, $28, %lo(_gp)
