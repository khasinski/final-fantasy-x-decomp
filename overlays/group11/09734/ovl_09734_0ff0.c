#include "common.h"

#include "ovl_resident.h"
extern float g_reaper_target_distance;
extern float g_reaper_anchor_offset_y;
extern float g_target_thickness_bias;
extern float g_reaper_pos[4];
extern float g_reaper_scale_vec[4];
extern s32 g_caster_id;
extern s32 g_target_id;
extern float g_target_optpos16[4];

extern s32 effect_chr_get_team_side(s32);
extern float doom_get_target_thickness(s32);
extern void MsGetMapCenter(void *);
extern void mtx_look_at(void *, void *, void *);

#define SHARED_FN doom_compute_anchor_pos
#define SHARED_S1 effect_chr_get_team_side
#define SHARED_S2 g_caster_id
#define SHARED_S3 g_target_id
#define SHARED_S4 doom_get_target_thickness
#include "shared/func_01B01038_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void doom_build_reaper_mtx(void *s3) {
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    s32 r[2];
    float vB0[4];
    float vC0[4];

    sceVu0UnitMatrix(s3);
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m0);
    r[0] = effect_chr_get_team_side(g_caster_id);
    r[1] = effect_chr_get_team_side(g_target_id);
    if (r[0] == 1 && r[1] == 1) {
        sceVu0CopyVector(vB0, g_target_optpos16);
        vB0[1] = g_reaper_pos[1];
        mtx_look_at(m1, vB0, g_reaper_pos);
    } else if (r[0] == 0 && r[1] == 0) {
        sceVu0CopyVector(vC0, g_target_optpos16);
        vC0[1] = g_reaper_pos[1];
        mtx_look_at(m1, vC0, g_reaper_pos);
    } else {
        MsGetChrPos(g_target_id, v80);
        MsGetChrPos(g_caster_id, v90);
        mtx_look_at(m1, v80, v90);
    }
    sceVu0MulMatrix(s3, m1, s3);
    sceVu0TransMatrix(s3, s3, g_reaper_pos);
    m0[0] = g_reaper_scale_vec[0] * 0.001f;
    m0[5] = g_reaper_scale_vec[1] * 0.001f;
    m0[10] = g_reaper_scale_vec[2] * 0.001f;
    sceVu0MulMatrix(s3, s3, m0);
}
