#include "effect_script.h"

void effect_motion_seq_init(int a, u32 b, u32 c);

EffectScriptWord *effect_script_op_wait(EffectScript *vm, EffectScriptWord *pc)
{
    vm->state = EFFECT_SCRIPT_WAIT_FRAMES;
    vm->wait = pc->cmd.arg;
    return pc + 1;
}

EffectScriptWord *effect_script_op_goto(EffectScript *vm, EffectScriptWord *pc)
{
    return pc[1].address;
}

EffectScriptWord *effect_script_op_goto_reg(EffectScript *vm, EffectScriptWord *pc)
{
    return vm->reg[pc->cmd.arg].address;
}

EffectScriptWord *effect_script_op_loop(EffectScript *vm, EffectScriptWord *pc)
{
    EffectScriptWord *next = pc + 1;
    vm->loop_cnt[vm->loop_sp] = pc->cmd.arg;
    vm->loop_pc[vm->loop_sp] = next;
    vm->loop_sp++;
    return next;
}

EffectScriptWord *effect_script_op_loop_end(EffectScript *vm, EffectScriptWord *pc)
{
    u8 idx = vm->loop_sp - 1;
    if (vm->loop_cnt[idx] != 0xFFFF) {
        vm->loop_cnt[idx]--;
    }
    if (vm->loop_cnt[idx] != 0) {
        return vm->loop_pc[idx];
    }
    vm->loop_sp--;
    return pc + 1;
}

EffectScriptWord *effect_script_op_call(EffectScript *vm, EffectScriptWord *pc)
{
    vm->call_pc[vm->call_sp] = pc + 2;
    vm->call_sp++;
    return pc[1].address;
}

EffectScriptWord *effect_script_op_return(EffectScript *vm, EffectScriptWord *pc)
{
    vm->call_sp--;
    return vm->call_pc[vm->call_sp];
}

EffectScriptWord *effect_script_op_call_native(EffectScript *vm, EffectScriptWord *pc)
{
    pc[1].callback();
    return pc + 2;
}

EffectScriptWord *effect_script_op_wait_native(EffectScript *vm, EffectScriptWord *pc)
{
    vm->state = EFFECT_SCRIPT_WAIT_CALLBACK;
    vm->onWait = pc[1].vmCallback;
    return pc + 2;
}

EffectScriptWord *effect_script_op_on_tick(EffectScript *vm, EffectScriptWord *pc)
{
    vm->onTick = pc[1].vmCallback;
    return pc + 2;
}

EffectScriptWord *effect_script_op_set_reg(EffectScript *vm, EffectScriptWord *pc)
{
    vm->reg[pc->cmd.arg].value = pc[1].value;
    return pc + 2;
}

EffectScriptWord *effect_script_op_set_reg_here(EffectScript *vm, EffectScriptWord *pc)
{
    EffectScriptWord *next = pc + 1;
    vm->reg[pc->cmd.arg].address = next;
    return next;
}

EffectScriptWord *effect_script_op_stop(EffectScript *vm, EffectScriptWord *pc)
{
    vm->state = EFFECT_SCRIPT_STOPPED;
    return pc;
}

EffectScriptWord *effect_script_op_motion_start(EffectScript *vm, EffectScriptWord *pc)
{
    effect_motion_seq_init(pc->signedHalf[1], pc[1].value, pc[2].value);
    return pc + 3;
}
