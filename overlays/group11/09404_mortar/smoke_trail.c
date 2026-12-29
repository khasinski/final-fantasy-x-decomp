/* Effect 09404 (Mortar): the caster charges at its attach point 6 while the screen darkens, then fires a shell that
 * flies in an arc to the middle of all targets and leaves a trail of smoke. A white flash, an explosion on the ground
 * and the damage to all targets follow. This file has the smoke, the explosion and rcef_ovl_init, which starts the
 * sequence of rcef tasks in scene.c. */
/* EE Battle-Effect Overlay: group 0x11, file 09404 (part 2: 0x01B01048..0x01B012A8, 4 functions) */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern RcefObj *g_shell_obj;
extern s32 g_smoke_trail_frames_left;
extern u8 g_effect_oef2_packet[];

void rcefTaskWaitAnimeEndSeq(W3Task *task);

extern void mortar_seq_init_wait_cue(W3Task *task);
extern void rcef_seq_task_finish(W3Task *task);
void mortar_smoke_puff_anime_task(W3Task *task);

void mortar_smoke_trail_emitter_task(W3Task *task)
{
    if (--g_smoke_trail_frames_left >= 0) {
        rcefMainCreateTask(&g_RcefMainCtx, mortar_smoke_puff_anime_task);
    } else {
        rcefTaskSetSeq(task, rcef_seq_task_finish);
    }
}

void mortar_smoke_puff_anime_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float pos[4];
    float rz;
    float sc;

    rz = (float)rand() * (1.0f / 2147483648.0f) * 360.0f;
    sc = (float)rand() * (1.0f / 2147483648.0f) * 0.2f + 0.2f;
    VU0_COPY_VEC_VF31(pos, g_shell_obj->pos);
    rcef_obj_set_pos(obj, pos[0], pos[1], pos[2]);
    rcef_obj_set_rot(obj, 0.0f, 0.0f, rz);
    rcef_obj_set_scale(obj, sc);
    obj->rgba[2] = obj->rgba[1] = obj->rgba[0] = 1.0f;
    obj->rgba[3] = 0.3f;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitAnimeEndSeq);
}

void mortar_ground_blast_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcef_obj_set_pos(obj, 0.0f, -0.1f, 0.0f);
    rcef_obj_set_scale(obj, 0.5f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_seq_init_wait_cue);
    return 0;
}
