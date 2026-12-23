#include "effect_script_commands.h"

void effect_tex_clut_cue_range(void *resource, u32 first, u32 last);
void effect_tex_clut_cue_poll(void);
void particle_mgr_free(void *manager, P8PObj *particle);
void effect_target_set_visible(int target, int visible);

void *effect_script_op_tex_cue(EffectScript *vm, EffectScriptTextures *cmd)
{
    effect_tex_clut_cue_range(cmd->resource, cmd->first, cmd->last);
    return cmd + 1;
}

void *effect_script_op_tex_poll(EffectScript *vm, EffectScriptShort *cmd)
{
    effect_tex_clut_cue_poll();
    return cmd + 1;
}

void *effect_script_op_particle_free(EffectScript *vm, EffectScriptParticleFree *cmd)
{
    particle_mgr_free(cmd->manager, cmd->particle);
    return cmd + 1;
}

void *effect_script_op_particle_pause(EffectScript *vm, EffectScriptParticlePause *cmd)
{
    if (cmd->paused == 1) {
        cmd->particle->flags |= 1;
    } else {
        cmd->particle->flags &= ~1;
    }
    return cmd + 1;
}

void *effect_script_op_target_visible(EffectScript *vm, EffectScriptTargetValue *cmd)
{
    effect_target_set_visible(cmd->target, cmd->value);
    return cmd + 1;
}
