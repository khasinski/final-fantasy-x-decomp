#include "targets_init.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/ego/scene_globals.h"

/* F14 (docs/overlay-families.tsv): effect target-list setup, linked into 116 containers.
 * The TU starts with func_01B02898 (a switch on MsGetChrModelID(id) - 4209 with a 28-entry
 * .rodata jump table at D_01B0CC20, else MsGetChrFly(id) != 0); it is left out of this unit
 * because verify_overlays.py links .text only and discards .rodata, so the jump-table
 * reference cannot be relocated. This unit starts at the second function. */

extern int g_caster_id;
extern int g_target_count;
extern float g_caster_ground_y;
#ifdef FFX_EFFECT_JP_060
extern u8 *g_target_ids;
#else
extern u8 g_target_ids[];
#endif
extern float g_target_btl_pos[][4];
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern u8 g_ego_camera_mtx[];
extern u8 g_ego_screen_mtx[];
extern u8 g_ego_world_screen_mtx[];

void EgoVec_init(EgoAttachArg *arg);
void EgoIVec_init(EgoAttachArg *arg);
void EgoStdMat_init(EgoStdMatInit *arg);

void ego_targets_update_btl_pos(void)
{
    int i;
    float *pos = g_target_btl_pos[0];

    for (i = 0; i < g_target_count; i++) {
        MsGetChrBtlPos(g_target_ids[i], pos);
        pos[3] = 1.0f;
        pos += 4;
    }
}

static inline void init_root_transform(EgoStdMat *obj, EgoVec *pos, EgoIVec *rot, EgoVec *scale)
{
    EgoStdMatInit link;
    link.obj = obj;
    link.ringParent = 0;
    link.parent = 0;
    link.positionNode = pos;
    link.rotationNode = rot;
    link.scaleNode = scale;
    EgoStdMat_init(&link);
}

void ego_root_mat_init(void)
{
    EgoAttachArg arg;

    arg.node = &g_root_pos.node;
    arg.parent = 0;
    EgoVec_init(&arg);
    g_root_pos.v.x = 0.0f;
    g_root_pos.v.w = 1.0f;
    g_root_pos.v.y = 0.0f;
    g_root_pos.v.z = 0.0f;

    arg.node = &g_root_rot.node;
    arg.parent = 0;
    EgoIVec_init(&arg);
    g_root_rot.v.x = 0;
    g_root_rot.v.y = 0;
    g_root_rot.v.z = 0;

    arg.node = &g_ego_unit_scale.node;
    arg.parent = 0;
    EgoVec_init(&arg);
    g_ego_unit_scale.v.x = 1.0f;
    g_ego_unit_scale.v.y = 1.0f;
    g_ego_unit_scale.v.z = 1.0f;
    g_ego_unit_scale.v.w = 1.0f;

    init_root_transform(&g_root_mat, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
}

void ego_targets_init_battle(int id)
{
    float pos[4];
#ifndef FFX_EFFECT_JP_060
    u8 *list;
    int i;
#endif

    g_effect_id = id;
    g_caster_id = MsGetEff2Chr(id);
#ifdef FFX_EFFECT_JP_060
    g_target_ids = MsGetTargetList(g_effect_id, &g_target_count);
#else
    list = MsGetTargetList(g_effect_id, &g_target_count);
    for (i = 0; i < g_target_count; i++) {
        g_target_ids[i] = list[i];
    }
#endif
    ego_targets_update_btl_pos();
    MsGetChrBtlPos(g_caster_id, pos);
    g_caster_ground_y = MsGetChrGround(g_caster_id);
    ego_root_mat_init();
}

void ego_targets_init_simple(int id)
{
    g_effect_id = id;
    ego_root_mat_init();
}

void ego_sync_camera_and_pause(void)
{
    MsCopyScreenMatrix(g_ego_screen_mtx);
    MsCopyCameraMatrix(g_ego_camera_mtx);
    sceVu0MulMatrix(g_ego_world_screen_mtx, g_ego_screen_mtx, g_ego_camera_mtx);
    sceVu0CopyMatrix(g_pppScreenMatrix, g_ego_screen_mtx);
    sceVu0CopyMatrix(g_pppCameraMatrix, g_ego_camera_mtx);
#ifndef FFX_EFFECT_JP_060
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
        g_update_paused = 1;
    } else {
        g_pppUpdatePaused = 0;
        g_update_paused = 0;
    }
#endif
}
