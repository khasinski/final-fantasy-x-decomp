#include "effect_script_commands.h"

EffectCamera *effect_camera_get_slot(int id);
void effect_camera_shake_start(EffectCamera *camera, int positionSamples, int targetSamples, float positionAmplitude,
                               float targetAmplitude);
void effect_camera_shake_stop(EffectCamera *camera);
void Sg_SetFocus(s32 index, s32 value);
void effect_target_bindeff_on(int target);

void *effect_script_op_camera_shake(EffectScript *vm, EffectScriptCameraShake *cmd)
{
    float positionAmplitude = EFFECT_SCRIPT_FIXED(cmd->positionAmplitude);
    float targetAmplitude = EFFECT_SCRIPT_FIXED(cmd->targetAmplitude);
    EffectCamera *camera = effect_camera_get_slot(cmd->camera);

    effect_camera_shake_start(camera, cmd->positionSamples, cmd->targetSamples, positionAmplitude, targetAmplitude);
    return cmd + 1;
}

void *effect_script_op_camera_shake_stop(EffectScript *vm, EffectScriptShort *cmd)
{
    effect_camera_shake_stop(effect_camera_get_slot(cmd->value));
    return cmd + 1;
}

void *effect_script_op_screen_focus(EffectScript *vm, EffectScriptIndexValue *cmd)
{
    Sg_SetFocus(cmd->index, cmd->value);
    return cmd + 1;
}

void *effect_script_op_target_bindeff_on(EffectScript *vm, EffectScriptTarget *cmd)
{
    effect_target_bindeff_on(cmd->target);
    return cmd + 1;
}
