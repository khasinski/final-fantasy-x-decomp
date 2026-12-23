#include "effect_script_commands.h"

void *effect_script_op_wait(EffectScript *vm, EffectScriptShort *cmd)
{
    vm->state = EFFECT_SCRIPT_WAIT_FRAMES;
    vm->wait = cmd->value;
    return cmd + 1;
}

void *effect_script_op_goto(EffectScript *vm, EffectScriptJump *cmd)
{
    return cmd->address;
}

void *effect_script_op_goto_reg(EffectScript *vm, EffectScriptShort *cmd)
{
    return vm->reg[cmd->value].address;
}

void *effect_script_op_loop(EffectScript *vm, EffectScriptShort *cmd)
{
    EffectScriptShort *next = cmd + 1;

    vm->loop_cnt[vm->loop_sp] = cmd->value;
    vm->loop_pc[vm->loop_sp] = next;
    vm->loop_sp++;
    return next;
}

void *effect_script_op_loop_end(EffectScript *vm, EffectScriptShort *cmd)
{
    u8 loop = vm->loop_sp - 1;

    if (vm->loop_cnt[loop] != EFFECT_SCRIPT_FOREVER) {
        vm->loop_cnt[loop]--;
    }
    if (vm->loop_cnt[loop] != 0) {
        return vm->loop_pc[loop];
    }
    vm->loop_sp--;
    return cmd + 1;
}

void *effect_script_op_call(EffectScript *vm, EffectScriptJump *cmd)
{
    vm->call_pc[vm->call_sp] = cmd + 1;
    vm->call_sp++;
    return cmd->address;
}

void *effect_script_op_return(EffectScript *vm, EffectScriptShort *cmd)
{
    vm->call_sp--;
    return vm->call_pc[vm->call_sp];
}
