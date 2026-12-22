#include "effect_script.h"
#include "p8_types.h"

void effect_tex_clut_cue_range(u32 a, u32 b, u32 c);
void effect_tex_clut_cue_poll(void);
void particle_mgr_free(u32 a, u32 b);
void effect_target_set_visible(s32 a, u32 b);

EffectScriptWord *effect_script_op_tex_cue(EffectScript *vm, EffectScriptWord *pc)
{
    effect_tex_clut_cue_range(pc[1].value, pc[2].half[0], pc[2].half[1]);
    return pc + 3;
}

EffectScriptWord *effect_script_op_tex_poll(EffectScript *vm, EffectScriptWord *pc)
{
    effect_tex_clut_cue_poll();
    return pc + 1;
}

EffectScriptWord *effect_script_op_particle_free(EffectScript *vm, EffectScriptWord *pc)
{
    particle_mgr_free(pc[1].value, pc[2].value);
    return pc + 3;
}

EffectScriptWord *effect_script_op_particle_flag0(EffectScript *vm, EffectScriptWord *pc)
{
    if (pc->cmd.arg == 1) {
        pc[1].particle->flags |= 1;
    } else {
        pc[1].particle->flags &= ~1;
    }
    return pc + 2;
}

EffectScriptWord *effect_script_op_target_visible(EffectScript *vm, EffectScriptWord *pc)
{
    effect_target_set_visible(pc->signedHalf[1], pc[1].value);
    return pc + 2;
}
