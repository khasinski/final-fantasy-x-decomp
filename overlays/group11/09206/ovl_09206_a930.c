#include "effect_script_flow.inc.c"

void effect_motion_seq_init(int target, void *sequence, void *commands);

void *effect_script_op_call_native(EffectScript *vm, EffectScriptNative *cmd)
{
    cmd->function.call();
    return cmd + 1;
}

void *effect_script_op_wait_native(EffectScript *vm, EffectScriptNative *cmd)
{
    vm->state = EFFECT_SCRIPT_WAIT_CALLBACK;
    vm->onWait = cmd->function.script;
    return cmd + 1;
}

void *effect_script_op_on_tick(EffectScript *vm, EffectScriptNative *cmd)
{
    vm->onTick = cmd->function.script;
    return cmd + 1;
}

void *effect_script_op_set_reg(EffectScript *vm, EffectScriptIndexValue *cmd)
{
    vm->reg[cmd->index].number = cmd->value;
    return cmd + 1;
}

void *effect_script_op_set_reg_here(EffectScript *vm, EffectScriptShort *cmd)
{
    EffectScriptShort *next = cmd + 1;

    vm->reg[cmd->value].address = next;
    return next;
}

void *effect_script_op_stop(EffectScript *vm, EffectScriptShort *cmd)
{
    vm->state = EFFECT_SCRIPT_STOPPED;
    return cmd;
}

void *effect_script_op_motion_start(EffectScript *vm, EffectScriptMotion *cmd)
{
    effect_motion_seq_init(cmd->target, cmd->sequence, cmd->commands);
    return cmd + 1;
}
