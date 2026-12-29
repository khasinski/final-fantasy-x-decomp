#include "common.h"

#include "shared/battle/resident_api.h"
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
#include "doom_anchor_position.inc.c"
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
    s32 side[2];
    float party_target[4];
    float enemy_target[4];

    sceVu0UnitMatrix(out_mtx);
    sceVu0UnitMatrix(look_mtx);
    sceVu0UnitMatrix(scale_mtx);
    side[0] = effect_chr_get_team_side(g_caster_id);
    side[1] = effect_chr_get_team_side(g_target_id);
    if (side[0] == 1 && side[1] == 1) {
        sceVu0CopyVector(party_target, g_target_optpos16);
        party_target[1] = g_reaper_pos[1];
        mtx_look_at(look_mtx, party_target, g_reaper_pos);
    } else if (side[0] == 0 && side[1] == 0) {
        sceVu0CopyVector(enemy_target, g_target_optpos16);
        enemy_target[1] = g_reaper_pos[1];
        mtx_look_at(look_mtx, enemy_target, g_reaper_pos);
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
