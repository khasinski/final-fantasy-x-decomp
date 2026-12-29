#include "shared/script/effect_script.h"
#include "shared/battle/resident_api.h"

extern EffectScriptOpcode g_effect_script_opcode_handlers[];


s32 effect_script_run_gated(EffectScript *script) {
    EffectScriptWord *p;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    p = script->pc;
    while (script->state == EFFECT_SCRIPT_RUNNING) {
        p = g_effect_script_opcode_handlers[p->opcode](script, p);
    }
    script->pc = p;

    switch (script->state) {
        case EFFECT_SCRIPT_STOPPED:
            return 1;
        case EFFECT_SCRIPT_WAIT_FRAMES:
            if (script->wait != EFFECT_SCRIPT_FOREVER) {
                script->wait--;
                if (script->wait == 0) {
                    script->state = EFFECT_SCRIPT_RUNNING;
                }
            }
            break;
        case EFFECT_SCRIPT_WAIT_CALLBACK:
            script->onWait(script);
            break;
        default:
            return 0;
    }
    if (script->onTick != 0) {
        script->onTick(script);
    }
    return 0;
}
