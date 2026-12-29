#include "effect_script_commands.h"
#include "shared/battle/resident_api.h"

void effect_target_set_draw_en_effect(int target, int on);
void effect_se_play(void *resource, int sound, int pan, int volumeScale);
void effect_sound_stream_cue(void *resource, int sound, int stream);
int effect_sound_cue_poll(void);
void effect_target_set_shadow(int target, int on);

void *effect_script_op_target_en_effect(EffectScript *vm, EffectScriptTargetValue *cmd)
{
    effect_target_set_draw_en_effect(cmd->target, cmd->value);
    return cmd + 1;
}

void *effect_script_op_se_on(EffectScript *vm, EffectScriptSound *cmd)
{
    effect_se_play(cmd->resource, cmd->sound, cmd->pan, cmd->volumeScale);
    return cmd + 1;
}

void *effect_script_op_se_stream_cue(EffectScript *vm, EffectScriptSoundStream *cmd)
{
    effect_sound_stream_cue(cmd->resource, cmd->sound, cmd->stream);
    return cmd + 1;
}

void *effect_script_op_se_poll(EffectScript *vm, EffectScriptShort *cmd)
{
    effect_sound_cue_poll();
    return cmd + 1;
}

void *effect_script_op_screen_blur(EffectScript *vm, EffectScriptShort *cmd)
{
    Sg_Blur(cmd->value);
    return cmd + 1;
}

void *effect_script_op_target_shadow(EffectScript *vm, EffectScriptTargetValue *cmd)
{
    effect_target_set_shadow(cmd->target, cmd->value);
    return cmd + 1;
}
