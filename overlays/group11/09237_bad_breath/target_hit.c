/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 3)
 * Load base: 0x01B00000, .text: 0x01B010F0..0x01B012C0 (4 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_seq.h"
#include "ffx/funcs_battle.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);

void bad_breath_seq_init_stream2_wait_cue(W3Task *t);
void rcef_seq_end_caster_motion0_finish(W3Task *t);

#define SHARED_FN bad_breath_target_hit_par_task
#define SHARED_S1 rcef_seq_task_finish
#include "shared/bad_breath_target_hit.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void bad_breath_caster_motion_7a_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0x7A);
    rcefTaskSetSeq(t, rcef_seq_end_caster_motion0_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_end_caster_motion0_finish(W3Task *t)
{
    MsEffectEndMotion(g_RcefMainCaster, 0);
    t->flags |= RCEF_TASK_END;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_seq_init_stream2_wait_cue);
    return 0;
}
