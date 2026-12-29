#include "scene.h"

s32 earthquake_init(s32 effect_id) {
    Mat4 m00;
    SceneVector v40;
    SceneVector v50;
    u8 *targets;
    s32 i;

    g_effect_id = effect_id;
    g_caster_id = MsGetEff2Chr(effect_id);
    targets = MsGetTargetList(g_effect_id, &g_target_count);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    g_caster_yaw16 = (s32)((Ch_GetDir(g_caster_chr) * 32768.0f) / 3.14159274f);

    for (i = 0; i < g_target_count; i++) {
        SceneTarget *t = &g_targets[i];
        s32 id = targets[i];
        t->id = id;
        t->chr = MsGetChrHandle(id);
        Ch_GetRootGlobalMatrix(t->chr, t->root.matrix);
        t->displaced.row[0] = t->root.row[0];
        t->displaced.row[1] = t->root.row[1];
        t->displaced.row[2] = t->root.row[2];
        t->displaced.row[3] = t->root.row[3];
    }

    Ch_GetRootGlobalMatrix(g_caster_chr, g_caster_rot_mtx);
    *(u_long128 *)g_caster_root_pos = *(u_long128 *)g_caster_rot_mtx[3];
    *(u_long128 *)g_caster_rot_mtx[3] = 0;
    g_caster_root_pos[3] = 1.0f;
    g_caster_rot_mtx[3][3] = 1.0f;
    sceVu0ScaleVector(g_caster_rot_mtx[0], g_caster_rot_mtx[0], 100.0f);
    sceVu0ScaleVector(g_caster_rot_mtx[1], g_caster_rot_mtx[1], 100.0f);
    sceVu0ScaleVector(g_caster_rot_mtx[2], g_caster_rot_mtx[2], 100.0f);

    pppGetRotMatrixY(m00, 0);
    sceVu0MulMatrix(g_caster_part_mtx, g_caster_rot_mtx, m00);
    *(u_long128 *)g_caster_part_mtx[3] = *(u_long128 *)g_caster_root_pos;
    g_caster_part_mtx[3][1] -= 25.0f;

    pppGetRotMatrixY(m00, 0);
    sceVu0MulMatrix(g_pos_x_part_mtx, g_caster_rot_mtx, m00);
    v40[0] = 50.0f;
    v40[1] = 0.0f;
    v40[2] = -50.0f;
    v40[3] = 1.0f;
    sceVu0ApplyMatrix(v50, g_caster_rot_mtx, v40);
    sceVu0AddVector(g_pos_x_part_mtx[3], g_caster_root_pos, v50);
    g_pos_x_part_mtx[3][3] = 1.0f;

    pppGetRotMatrixY(m00, 0);
    sceVu0MulMatrix(g_neg_x_part_mtx, g_caster_rot_mtx, m00);
    v40[0] = -50.0f;
    v40[1] = 0.0f;
    v40[2] = -50.0f;
    v40[3] = 1.0f;
    sceVu0ApplyMatrix(v50, g_caster_rot_mtx, v40);
    sceVu0AddVector(g_neg_x_part_mtx[3], g_caster_root_pos, v50);
    g_neg_x_part_mtx[3][3] = 1.0f;

    g_effect_frame = 0;
    opus_cue_oef2_tex_sound_shapes(g_effect_oef2_data);
    _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x100000);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_center_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 0), 1);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_pos_x_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 1), 1);
    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(&g_neg_x_part, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, 2), 1);
    g_neg_x_part.slotIndex = 1;
    g_pos_x_part.slotIndex = 1;
    g_center_part.slotIndex = 1;
    earthquake_debris_clear();
    return 0;
}
