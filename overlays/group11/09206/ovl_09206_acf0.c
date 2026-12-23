#include "effect_script_commands.h"

void effect_camera_set_active(u32 id);
EffectCamera *effect_camera_get_slot(int id);
void effect_camera_track_set_table(EffectCamera *camera, int vector, float *keys, int count, int framesPerKey);

void *effect_script_op_camera_select(EffectScript *vm, EffectScriptShort *cmd)
{
    effect_camera_set_active(cmd->value);
    return cmd + 1;
}

void *effect_script_op_camera_depth(EffectScript *vm, EffectScriptCameraValue *cmd)
{
    EffectCamera *camera = effect_camera_get_slot(cmd->camera);

    camera->screenDepth = *cmd->value;
    return cmd + 1;
}

void *effect_script_op_camera_position(EffectScript *vm, EffectScriptCameraValue *cmd)
{
    EffectCamera *camera = effect_camera_get_slot(cmd->camera);
    float *value = cmd->value;
    float x = value[0];
    float y = value[1];
    float z = value[2];

    camera->position.x = x;
    camera->position.y = y;
    camera->position.z = z;
    return cmd + 1;
}

void *effect_script_op_camera_target(EffectScript *vm, EffectScriptCameraValue *cmd)
{
    EffectCamera *camera = effect_camera_get_slot(cmd->camera);
    float *value = cmd->value;
    float x = value[0];
    float y = value[1];
    float z = value[2];

    camera->target.x = x;
    camera->target.y = y;
    camera->target.z = z;
    return cmd + 1;
}

void *effect_script_op_camera_roll(EffectScript *vm, EffectScriptCameraValue *cmd)
{
    EffectCamera *camera = effect_camera_get_slot(cmd->camera);

    camera->roll = *cmd->value;
    return cmd + 1;
}

void *effect_script_op_camera_track_table(EffectScript *vm, EffectScriptCameraTrack *cmd)
{
    EffectCamera *camera = effect_camera_get_slot(cmd->camera);

    effect_camera_track_set_table(camera, cmd->vector, cmd->keys, cmd->count, cmd->framesPerKey);
    return cmd + 1;
}
