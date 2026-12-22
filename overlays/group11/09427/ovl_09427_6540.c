/* Shared 09427-cluster script ops 6540..674c (524 B span / 500 B code, 10 funcs). */

#include "effect_script.h"

extern void effect_target_bindeff_off(int);
extern void effect_set_other_allies_visible(int);
extern void *effect_camera_get_slot(int);
extern void effect_camera_track_set_table_eased(void *, int, int, int, int, int);
extern void effect_camera_track_set_orbit_eased(void *, int, int, int, int, int);
extern void effect_set_map_render(int);
extern void effect_vibrate_stream_play(int, int, int);
extern void effect_set_party_visible(int);
extern void effect_hide_opponents_if_allowed(void);

EffectScriptWord *effect_script_op_target_bindeff_off(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_target_bindeff_off(pc->signedHalf[1]);
    return pc + 1;
}

EffectScriptWord *effect_script_op_other_allies_visible(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_set_other_allies_visible(pc[1].number);
    return pc + 2;
}

EffectScriptWord *effect_script_op_camera_track_table_eased(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_camera_track_set_table_eased(effect_camera_get_slot(pc->cmd.arg), pc[1].number, pc[2].number, pc[3].number, pc[4].number, pc[5].number);
    return pc + 6;
}

EffectScriptWord *effect_script_op_camera_track_orbit_eased(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_camera_track_set_orbit_eased(effect_camera_get_slot(pc->cmd.arg), pc[1].number, pc[2].number, pc[3].number, pc[4].number, pc[5].number);
    return pc + 6;
}

EffectScriptWord *effect_script_op_map_render(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_set_map_render(pc[1].number);
    return pc + 2;
}

EffectScriptWord *effect_script_op_goto_if_native(EffectScript *ctx, EffectScriptWord *pc)
{
    if (pc[1].predicate() == 1) {
        return pc[2].address;
    }
    return pc + 3;
}

EffectScriptWord *effect_script_op_vibrate(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_vibrate_stream_play(pc[1].number, pc->signedHalf[1], pc[2].number);
    return pc + 3;
}

EffectScriptWord *effect_script_op_party_visible(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_set_party_visible(pc[1].number);
    return pc + 2;
}

EffectScriptWord *effect_script_op_hide_opponents_if_allowed(EffectScript *ctx, EffectScriptWord *pc)
{
    effect_hide_opponents_if_allowed();
    return pc + 1;
}

void effect_script_start(EffectScript *ctx, EffectScriptWord *pc)
{
    ctx->pc = pc;
    ctx->onTick = 0;
    ctx->loop_sp = 0;
    ctx->call_sp = 0;
    ctx->state = EFFECT_SCRIPT_RUNNING;
}
