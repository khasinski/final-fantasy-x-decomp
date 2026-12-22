#include "effect_script.h"

#define CAMERA_RANDOM fn_002b3db0
#define CAMERA_SHAKE effect_camera_shake_apply
#include "effect_camera_shake.inc.c"

EffectScriptWord *effect_script_op_wait(EffectScript *a0, EffectScriptWord *a1) {
    a0->state = EFFECT_SCRIPT_WAIT_FRAMES;
    a0->wait = a1->cmd.arg;
    return a1 + 1;
}

EffectScriptWord *effect_script_op_goto(EffectScript *a0, EffectScriptWord *a1) {
    return a1[1].address;
}

EffectScriptWord *effect_script_op_goto_reg(EffectScript *a0, EffectScriptWord *a1) {
    return a0->reg[a1->cmd.arg].address;
}

EffectScriptWord *effect_script_op_loop(EffectScript *a0, EffectScriptWord *a1) {
    EffectScriptWord *ret = a1 + 1;
    a0->loop_cnt[a0->loop_sp] = a1->cmd.arg;
    a0->loop_pc[a0->loop_sp] = ret;
    a0->loop_sp++;
    return ret;
}

EffectScriptWord *effect_script_op_loop_end(EffectScript *a0, EffectScriptWord *a1) {
    u8 idx = a0->loop_sp - 1;
    if (a0->loop_cnt[idx] != 0xFFFF) {
        a0->loop_cnt[idx]--;
    }
    if (a0->loop_cnt[idx] != 0) {
        return a0->loop_pc[idx];
    }
    a0->loop_sp--;
    return a1 + 1;
}

EffectScriptWord *effect_script_op_call(EffectScript *a0, EffectScriptWord *a1) {
    a0->call_pc[a0->call_sp] = a1 + 2;
    a0->call_sp++;
    return a1[1].address;
}

EffectScriptWord *effect_script_op_return(EffectScript *a0) {
    a0->call_sp--;
    return a0->call_pc[a0->call_sp];
}
