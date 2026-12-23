/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 3)
 * Load base: 0x01B00000, .text: 0x01B010F0..0x01B012C0 (4 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00478[];
extern u8 D_01B00480[0x38];
extern u8 D_01B01440[];
extern s32 g_RcefMainCaster;

void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);
void MsEffectEndMotion(int chr, int a1);

void bad_breath_seq_init_stream2_wait_cue(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void rcef_seq_end_caster_motion0_finish(W3Task *t);

#define SHARED_FN bad_breath_target_hit_par_task
#define SHARED_S1 rcef_seq_task_finish
#include "shared/func_01B010F0_09237.inc.c"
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
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01440, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00478, (struct HeapMgr *)D_01B00480);
    rcefMainCreateTask(&D_00313CB0, bad_breath_seq_init_stream2_wait_cue);
    return 0;
}
