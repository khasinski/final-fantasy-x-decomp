# Test only. Lives in unused probe padding of the +8192 PAL link.
# Mailbox at 0x1000d0: stage, captured RA, OEF2 pointer, encounter
# requested, character array, model and number of ticks with a model.
.set noreorder
.text
.globl test_tick
test_tick:
  addiu $sp,$sp,-32
  sd $ra,16($sp)
  jal MsBattleProcess
   nop
  lui $t0,0x10
  lw $t1,0xd0($t0)
  bnez $t1,wait_load
   nop
  lw $t2,g_SgFrameCount
  sltiu $t2,$t2,80
  bnez $t2,done
   nop
  lw $t2,g_BtlEffectFiles
  beqz $t2,done
   nop
  lw $t1,0xdc($t0)
  bnez $t1,battle
   nop
  addiu $t1,$zero,1
  sw $t1,0xdc($t0)
  move $a0,$zero
  addiu $a1,$zero,1
  move $a2,$zero
  jal MsBattleExe
   move $a3,$zero
  b done
   nop
# Wait for model setup. Five ticks still reached missing character data.
battle:
  lw $t2,g_MsBtlChrMemBase
  beqz $t2,done
   sw $t2,0xe0($t0)
  lw $t2,0($t2)
  beqz $t2,done
   sw $t2,0xe4($t0)
  lw $t1,0xe8($t0)
  addiu $t1,$t1,1
  sw $t1,0xe8($t0)
  sltiu $t2,$t1,100
  bnez $t2,done
   nop
  addiu $t1,$zero,1
  sw $t1,0xd0($t0)
  jal MsEventEffectRead
   addiu $a0,$zero,76
  b done
   nop
wait_load:
  addiu $t2,$zero,1
  bne $t1,$t2,done
   nop
  lbu $t1,g_MsEventEffectState
  addiu $t2,$zero,3
  bne $t1,$t2,done
   nop
  addiu $t1,$zero,2
  sw $t1,0xd0($t0)
  jal MsEventEffectStart
   move $a0,$zero
  lui $t0,0x10
  addiu $t1,$zero,3
  sw $t1,0xd0($t0)
done:
  ld $ra,16($sp)
  jr $ra
   addiu $sp,$sp,32
.org 0x200
# Only record the call from fire_init. Replay op_oef2_set2 for every caller.
trace:
  lui $t0,0x1b0
  ori $t0,$t0,0x1ebc
  bne $ra,$t0,original
   lui $t0,0x10
  sw $ra,0xd4($t0)
  sw $a0,0xd8($t0)
original:
  lw $a1,60($a0)
  j op_oef2_set
   addu $a1,$a0,$a1
