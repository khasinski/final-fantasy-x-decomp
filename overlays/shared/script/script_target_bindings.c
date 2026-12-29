#include "effect_script_commands.h"

void effect_target_bindeff_off(int target);
void effect_set_other_allies_visible(int visible);
EffectCamera *effect_camera_get_slot(int id);
void effect_camera_track_set_table_eased(EffectCamera *camera, int vector, float *keys, float *curve, int count,
                                         int framesPerKey);
void effect_camera_track_set_orbit_eased(EffectCamera *camera, int vector, float *keys, float *curve, int count,
                                         int framesPerKey);
void effect_set_map_render(int on);
void effect_vibrate_stream_play(void *resource, int entry, int vibration);
void effect_set_party_visible(int visible);
void effect_hide_opponents_if_allowed(void);

void *effect_script_op_target_bindeff_off(EffectScript *vm, EffectScriptTarget *cmd)
{
    effect_target_bindeff_off(cmd->target);
    return cmd + 1;
}

void *effect_script_op_other_allies_visible(EffectScript *vm, EffectScriptIndexValue *cmd)
{
    effect_set_other_allies_visible(cmd->value);
    return cmd + 1;
}

void *effect_script_op_camera_track_table_eased(EffectScript *vm, EffectScriptCameraTrackEased *cmd)
{
    effect_camera_track_set_table_eased(effect_camera_get_slot(cmd->camera), cmd->vector, cmd->keys, cmd->curve,
                                        cmd->count, cmd->framesPerKey);
    return cmd + 1;
}

void *effect_script_op_camera_track_orbit_eased(EffectScript *vm, EffectScriptCameraTrackEased *cmd)
{
    effect_camera_track_set_orbit_eased(effect_camera_get_slot(cmd->camera), cmd->vector, cmd->keys, cmd->curve,
                                        cmd->count, cmd->framesPerKey);
    return cmd + 1;
}

void *effect_script_op_map_render(EffectScript *vm, EffectScriptIndexValue *cmd)
{
    effect_set_map_render(cmd->value);
    return cmd + 1;
}

void *effect_script_op_goto_if_native(EffectScript *vm, EffectScriptBranch *cmd)
{
    if (cmd->condition() == 1) {
        return cmd->address;
    }
    return cmd + 1;
}

void *effect_script_op_vibrate(EffectScript *vm, EffectScriptVibration *cmd)
{
    effect_vibrate_stream_play(cmd->resource, cmd->entry, cmd->vibration);
    return cmd + 1;
}

void *effect_script_op_party_visible(EffectScript *vm, EffectScriptIndexValue *cmd)
{
    effect_set_party_visible(cmd->value);
    return cmd + 1;
}

void *effect_script_op_hide_opponents_if_allowed(EffectScript *vm, EffectScriptShort *cmd)
{
    effect_hide_opponents_if_allowed();
    return cmd + 1;
}

void effect_script_start(EffectScript *vm, EffectScriptWord *script)
{
    vm->pc = script;
    vm->onTick = 0;
    vm->loop_sp = 0;
    vm->call_sp = 0;
    vm->state = EFFECT_SCRIPT_RUNNING;
}
