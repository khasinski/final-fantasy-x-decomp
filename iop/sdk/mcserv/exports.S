/* Export table of mcserv 2.1, the first object of the module. Kept as assembly: the table and its
   do-nothing entry are one object in the original (no 16-byte alignment between them), so the
   stub cannot come from a C unit. */
    .text
    .set noreorder

    .globl _exp_mcserv
_exp_mcserv:
    .word 0x41c00000, 0x0, 0x201
    .ascii "mcserv"
    .space 2
    .word mcserv_nop
    .word mcserv_nop
    .word mcserv_nop
    .word mcserv_nop
    .word mcserv_nop
    .word McServChangeThreadPriority
    .word mcserv_nop
    .word mcserv_nop
    .word 0
mcserv_nop:
    jr $31
    nop
