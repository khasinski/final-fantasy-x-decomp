#include "effect_script.h"
#include "effect_camera.h"

EffectCamera *func_01B09BE8(int id);
void func_01B0A070(EffectCamera *slot, int samples1, int samples0, float amplitude1, float amplitude0);
void func_01B0A090(EffectCamera *slot);
void Sg_SetFocus(u32 a, u32 b);
void effect_target_bindeff_on(s32 a);

EffectScriptWord *func_01B0B110(EffectScript *vm, EffectScriptWord *pc)
{
    float a = (float)(pc[1].fixed) * (1.0f / 4096.0f);
    float b = (float)(pc[2].fixed) * (1.0f / 4096.0f);
    EffectCamera *s = func_01B09BE8(pc->cmd.arg);
    func_01B0A070(s, pc[3].half[0], pc[3].half[1], a, b);
    return pc + 4;
}

EffectScriptWord *func_01B0B188(EffectScript *vm, EffectScriptWord *pc)
{
    func_01B0A090(func_01B09BE8(pc->cmd.arg));
    return pc + 1;
}

EffectScriptWord *func_01B0B1C0(EffectScript *vm, EffectScriptWord *pc)
{
    Sg_SetFocus(pc->cmd.arg, pc[1].value);
    return pc + 2;
}

EffectScriptWord *func_01B0B1F0(EffectScript *vm, EffectScriptWord *pc)
{
    effect_target_bindeff_on(pc->signedHalf[1]);
    return pc + 1;
}
