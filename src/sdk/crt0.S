/* EE startup. The kernel supplies the initial stack and command-line buffer. */
.set noat
.set noreorder
.text
.globl func_00100000
.type func_00100000, @function
func_00100000:
    nop
.size func_00100000, .-func_00100000
    nop

.globl func_00100008
.type func_00100008, @function
func_00100008:
    lui    $2, %hi(g_CdDecodeWork)
    lui    $3, %hi(g_EeBssEnd)
    addiu  $2, $2, %lo(g_CdDecodeWork)
    addiu  $3, $3, %lo(g_EeBssEnd)
1:
    nop
    nop
    sq     $0, 0($2)
    sltu   $1, $2, $3
    nop
    bnez   $1, 1b
     addiu $2, $2, 16

    /* Set up the main thread with 64 KiB of stack. */
    lui    $4, %hi(g_GpValue)
    lui    $5, 0x7f
    lui    $6, 1
    lui    $7, %hi(g_EeArgs)
    lui    $8, %hi(func_001000C0)
    addiu  $4, $4, %lo(g_GpValue)
    addiu  $5, $5, 0
    addiu  $6, $6, 0
    addiu  $7, $7, %lo(g_EeArgs)
    addiu  $8, $8, %lo(func_001000C0)
    daddu  $28, $4, $0
    addiu  $3, $0, 60
    syscall
    daddu  $29, $2, $0

    /* The early runtime requests a fixed heap and skips _InitSys. */
    lui    $4, %hi(g_EeBssEnd)
#ifdef FFX_CRT_EARLY
    addiu  $4, $4, %lo(g_EeBssEnd)
    lui    $5, 0x400
#else
    lui    $5, 0
    addiu  $4, $4, %lo(g_EeBssEnd)
    addiu  $5, $5, -1
#endif
    addiu  $3, $0, 61
    syscall
#ifndef FFX_CRT_EARLY
    jal    _InitSys
     nop
#endif
    jal    FlushCache
     daddu $4, $0, $0
    ei
    lui    $2, %hi(g_EeArgs)
    addiu  $2, $2, %lo(g_EeArgs)
    lw     $4, 0($2)
    jal    Sg_Main
     addiu $5, $2, 4
    j      func_002F8000
     daddu $4, $2, $0
.size func_00100008, .-func_00100008
#ifndef FFX_CRT_EARLY
    nop
#endif
.globl func_001000B8
.type func_001000B8, @function
func_001000B8:
    j      func_002F8000
     daddu $4, $0, $0
.size func_001000B8, .-func_001000B8

.globl func_001000C0
.type func_001000C0, @function
func_001000C0:
    addiu  $3, $0, 35
    syscall
.size func_001000C0, .-func_001000C0
