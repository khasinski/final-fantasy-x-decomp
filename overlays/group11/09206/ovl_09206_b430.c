#include "effect_script.h"

extern EffectScriptOpcode g_effect_script_opcode_handlers[];

s32 effect_script_run(EffectScript *vm)
{
    EffectScriptWord *pc = vm->pc;

    while (vm->state == EFFECT_SCRIPT_RUNNING) {
        pc = g_effect_script_opcode_handlers[pc->opcode](vm, pc);
    }
    vm->pc = pc;

    switch (vm->state) {
    case EFFECT_SCRIPT_STOPPED:
        return 1;
    case EFFECT_SCRIPT_WAIT_FRAMES:
        if (vm->wait != EFFECT_SCRIPT_FOREVER) {
            if (--vm->wait == 0) {
                vm->state = EFFECT_SCRIPT_RUNNING;
            }
        }
        break;
    case EFFECT_SCRIPT_WAIT_CALLBACK:
        vm->onWait(vm);
        break;
    default:
        return 0;
    }

    if (vm->onTick != 0) {
        vm->onTick(vm);
    }

    return 0;
}
