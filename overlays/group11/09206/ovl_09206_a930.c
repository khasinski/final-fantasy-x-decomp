#include "effect_script.h"

void effect_motion_seq_init(int a, u32 b, u32 c);

EffectScriptWord *func_01B0A930(EffectScript *vm, EffectScriptWord *pc)
{
    vm->state = EFFECT_SCRIPT_WAIT_FRAMES;
    vm->wait = pc->cmd.arg;
    return pc + 1;
}

EffectScriptWord *func_01B0A948(EffectScript *vm, EffectScriptWord *pc)
{
    return pc[1].address;
}

EffectScriptWord *func_01B0A950(EffectScript *vm, EffectScriptWord *pc)
{
    return vm->reg[pc->cmd.arg].address;
}

EffectScriptWord *func_01B0A968(EffectScript *vm, EffectScriptWord *pc)
{
    EffectScriptWord *next = pc + 1;
    vm->loop_cnt[vm->loop_sp] = pc->cmd.arg;
    vm->loop_pc[vm->loop_sp] = next;
    vm->loop_sp++;
    return next;
}

EffectScriptWord *func_01B0A9A8(EffectScript *vm, EffectScriptWord *pc)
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

EffectScriptWord *func_01B0AA10(EffectScript *vm, EffectScriptWord *pc)
{
    vm->call_pc[vm->call_sp] = pc + 2;
    vm->call_sp++;
    return pc[1].address;
}

EffectScriptWord *func_01B0AA38(EffectScript *vm, EffectScriptWord *pc)
{
    vm->call_sp--;
    return vm->call_pc[vm->call_sp];
}

EffectScriptWord *func_01B0AA58(EffectScript *vm, EffectScriptWord *pc)
{
    pc[1].callback();
    return pc + 2;
}

EffectScriptWord *func_01B0AA88(EffectScript *vm, EffectScriptWord *pc)
{
    vm->state = EFFECT_SCRIPT_WAIT_CALLBACK;
    vm->onWait = pc[1].vmCallback;
    return pc + 2;
}

EffectScriptWord *func_01B0AAA0(EffectScript *vm, EffectScriptWord *pc)
{
    vm->onTick = pc[1].vmCallback;
    return pc + 2;
}

EffectScriptWord *func_01B0AAB0(EffectScript *vm, EffectScriptWord *pc)
{
    vm->reg[pc->cmd.arg].value = pc[1].value;
    return pc + 2;
}

EffectScriptWord *func_01B0AAD0(EffectScript *vm, EffectScriptWord *pc)
{
    EffectScriptWord *next = pc + 1;
    vm->reg[pc->cmd.arg].address = next;
    return next;
}

EffectScriptWord *func_01B0AAF0(EffectScript *vm, EffectScriptWord *pc)
{
    vm->state = EFFECT_SCRIPT_STOPPED;
    return pc;
}

EffectScriptWord *func_01B0AB00(EffectScript *vm, EffectScriptWord *pc)
{
    effect_motion_seq_init(pc->signedHalf[1], pc[1].value, pc[2].value);
    return pc + 3;
}
