/* EE Battle-Effect Overlay: group 0x11, file 09404 (part 2: 0x01B01048..0x01B012A8, 4 functions) */
#include "rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern RcefObj *g_shell_obj;
extern s32 g_smoke_trail_frames_left;
extern u8 g_effect_oef2_packet[];

void rcefTaskWaitAnimeEndSeq(W3Task *t);

extern void mortar_seq_init_wait_cue(W3Task *t);
extern void rcef_seq_task_finish(W3Task *t);
void mortar_smoke_puff_anime_task(W3Task *t);

void mortar_smoke_trail_emitter_task(W3Task *t)
{
    if (--g_smoke_trail_frames_left >= 0) {
        rcefMainCreateTask(&g_RcefMainCtx, mortar_smoke_puff_anime_task);
    } else {
        rcefTaskSetSeq(t, rcef_seq_task_finish);
    }
}

void mortar_smoke_puff_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float pos[4];
    float rz;
    float sc;

    rz = (float)rand() * (1.0f / 2147483648.0f) * 360.0f;
    sc = (float)rand() * (1.0f / 2147483648.0f) * 0.2f + 0.2f;
    VU0_COPY_VEC_VF31(pos, g_shell_obj->pos);
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = rz;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = sc;
    o->scale[3] = 0;
    o->rgba[2] = o->rgba[1] = o->rgba[0] = 1.0f;
    o->rgba[3] = 0.3f;
    o->flagsBC |= 0x4000;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

void mortar_ground_blast_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->pos[0] = 0.0f;
    o->pos[1] = -0.1f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.5f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_seq_init_wait_cue);
    return 0;
}
