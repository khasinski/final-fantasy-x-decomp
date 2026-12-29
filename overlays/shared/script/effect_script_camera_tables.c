#include "effect_script_commands.h"

EffectCamera *effect_camera_get_slot(int id);
void effect_camera_track_set_orbit(EffectCamera *camera, int vector, float *keys, int count, int framesPerKey);
void effect_camera_roll_set_table(EffectCamera *camera, float *keys, int count, int framesPerKey);
void effect_camera_depth_set_table(EffectCamera *camera, float *keys, int count, int framesPerKey);

void *effect_script_op_camera_track_orbit(EffectScript *vm, EffectScriptCameraTrack *cmd)
{
    effect_camera_track_set_orbit(effect_camera_get_slot(cmd->camera), cmd->vector, cmd->keys, cmd->count,
                                  cmd->framesPerKey);
    return cmd + 1;
}

void *effect_script_op_camera_roll_table(EffectScript *vm, EffectScriptCameraRamp *cmd)
{
    effect_camera_roll_set_table(effect_camera_get_slot(cmd->camera), cmd->keys, cmd->count, cmd->framesPerKey);
    return cmd + 1;
}

void *effect_script_op_camera_depth_table(EffectScript *vm, EffectScriptCameraRamp *cmd)
{
    effect_camera_depth_set_table(effect_camera_get_slot(cmd->camera), cmd->keys, cmd->count, cmd->framesPerKey);
    return cmd + 1;
}
