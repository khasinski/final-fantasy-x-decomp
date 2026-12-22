#include "effect_script.h"
#include "effect_camera.h"

EffectCamera *effect_camera_get_slot(int id);
void effect_camera_shake_start(EffectCamera *slot, int samples1, int samples0, float amplitude1, float amplitude0);
void effect_camera_shake_stop(EffectCamera *slot);
void Sg_SetFocus(u32 a, u32 b);
void effect_target_bindeff_on(s32 a);

EffectScriptWord *effect_script_op_camera_shake(EffectScript *vm, EffectScriptWord *pc)
{
    float a = (float)(pc[1].fixed) * (1.0f / 4096.0f);
    float b = (float)(pc[2].fixed) * (1.0f / 4096.0f);
    EffectCamera *s = effect_camera_get_slot(pc->cmd.arg);
    effect_camera_shake_start(s, pc[3].half[0], pc[3].half[1], a, b);
    return pc + 4;
}

EffectScriptWord *effect_script_op_camera_shake_stop(EffectScript *vm, EffectScriptWord *pc)
{
    effect_camera_shake_stop(effect_camera_get_slot(pc->cmd.arg));
    return pc + 1;
}

EffectScriptWord *effect_script_op_screen_focus(EffectScript *vm, EffectScriptWord *pc)
{
    Sg_SetFocus(pc->cmd.arg, pc[1].value);
    return pc + 2;
}

EffectScriptWord *effect_script_op_target_bindeff_on(EffectScript *vm, EffectScriptWord *pc)
{
    effect_target_bindeff_on(pc->signedHalf[1]);
    return pc + 1;
}
