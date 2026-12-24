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

void doom_build_reaper_mtx(void *out_mtx) {
    float scale_mtx[16];
    float look_mtx[16];
    float target_pos[4];
    float caster_pos[4];
    s32 r[2];
    float vB0[4];
    float vC0[4];

    sceVu0UnitMatrix(out_mtx);
    sceVu0UnitMatrix(look_mtx);
    sceVu0UnitMatrix(scale_mtx);
    r[0] = effect_chr_get_team_side(g_caster_id);
    r[1] = effect_chr_get_team_side(g_target_id);
    if (r[0] == 1 && r[1] == 1) {
        sceVu0CopyVector(vB0, g_target_optpos16);
        vB0[1] = g_reaper_pos[1];
        mtx_look_at(look_mtx, vB0, g_reaper_pos);
    } else if (r[0] == 0 && r[1] == 0) {
        sceVu0CopyVector(vC0, g_target_optpos16);
        vC0[1] = g_reaper_pos[1];
        mtx_look_at(look_mtx, vC0, g_reaper_pos);
    } else {
        MsGetChrPos(g_target_id, target_pos);
        MsGetChrPos(g_caster_id, caster_pos);
        mtx_look_at(look_mtx, target_pos, caster_pos);
    }
    sceVu0MulMatrix(out_mtx, look_mtx, out_mtx);
    sceVu0TransMatrix(out_mtx, out_mtx, g_reaper_pos);
    scale_mtx[0] = g_reaper_scale_vec[0] * 0.001f;
    scale_mtx[5] = g_reaper_scale_vec[1] * 0.001f;
    scale_mtx[10] = g_reaper_scale_vec[2] * 0.001f;
    sceVu0MulMatrix(out_mtx, out_mtx, scale_mtx);
}
