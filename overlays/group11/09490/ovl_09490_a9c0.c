#include "effect_script.h"
#include "ovl_resident.h"

extern EffectScriptOpcode g_effect_script_opcode_handlers[];


s32 effect_script_run_gated(EffectScript *arg0) {
    EffectScriptWord *p;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    p = arg0->pc;
    while (arg0->state == EFFECT_SCRIPT_RUNNING) {
        p = g_effect_script_opcode_handlers[p->opcode](arg0, p);
    }
    arg0->pc = p;

    switch (arg0->state) {
        case EFFECT_SCRIPT_STOPPED:
            return 1;
        case EFFECT_SCRIPT_WAIT_FRAMES:
            if (arg0->wait != EFFECT_SCRIPT_FOREVER) {
                arg0->wait--;
                if (arg0->wait == 0) {
                    arg0->state = EFFECT_SCRIPT_RUNNING;
                }
            }
            break;
        case EFFECT_SCRIPT_WAIT_CALLBACK:
            arg0->onWait(arg0);
            break;
        default:
            return 0;
    }
    if (arg0->onTick != 0) {
        arg0->onTick(arg0);
    }
    return 0;
}
