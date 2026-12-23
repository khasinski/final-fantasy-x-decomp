#include "effect_script_commands.h"

void effect_target_set_shade_color(int target, float red, float green, float blue, int frames);
void effect_target_set_transparent(int target, float alpha, int frames);

void *effect_script_op_target_shade(EffectScript *vm, EffectScriptShade *cmd)
{
    effect_target_set_shade_color(cmd->target, EFFECT_SCRIPT_FIXED(cmd->red), EFFECT_SCRIPT_FIXED(cmd->green),
                                  EFFECT_SCRIPT_FIXED(cmd->blue), cmd->frames);
    return cmd + 1;
}

void *effect_script_op_target_alpha(EffectScript *vm, EffectScriptAlpha *cmd)
{
    effect_target_set_transparent(cmd->target, EFFECT_SCRIPT_FIXED(cmd->alpha), cmd->frames);
    return cmd + 1;
}
