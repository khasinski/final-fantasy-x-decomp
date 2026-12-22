#include "effect_script.h"

void effect_target_set_shade_color(s32 a, float x, float y, float z, u32 b);
void effect_target_set_transparent(s32 a, float x, u32 b);

EffectScriptWord *effect_script_op_target_shade(EffectScript *vm, EffectScriptWord *pc)
{
    effect_target_set_shade_color(
        pc->signedHalf[1],
        (float)(pc[1].fixed) * (1.0f / 4096.0f),
        (float)(pc[2].fixed) * (1.0f / 4096.0f),
        (float)(pc[3].fixed) * (1.0f / 4096.0f),
        pc[4].value);
    return pc + 5;
}

EffectScriptWord *effect_script_op_target_alpha(EffectScript *vm, EffectScriptWord *pc)
{
    effect_target_set_transparent(
        pc->signedHalf[1],
        (float)(pc[1].fixed) * (1.0f / 4096.0f),
        pc[2].value);
    return pc + 3;
}
