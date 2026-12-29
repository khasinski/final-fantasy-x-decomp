#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
extern float g_reaper_pos[4];
extern s32 g_caster_id;
extern s32 g_target_id;
extern float g_target_optpos16[4];

extern void mtx_look_at(void *, void *, void *);

void doom_build_reaper_mtx(void *s1) {
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    s32 team[2];

    sceVu0UnitMatrix(s1);
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m0);
    team[0] = effect_chr_get_team_side(g_caster_id);
    team[1] = effect_chr_get_team_side(g_target_id);
    if (team[0] == 1 && team[1] == 1) {
        float vB0[4];
        sceVu0CopyVector(vB0, g_target_optpos16);
        vB0[1] = g_reaper_pos[1];
        mtx_look_at(m1, vB0, g_reaper_pos);
    } else if (team[0] == 0 && team[1] == 0) {
        float vC0[4];
        sceVu0CopyVector(vC0, g_target_optpos16);
        vC0[1] = g_reaper_pos[1];
        mtx_look_at(m1, vC0, g_reaper_pos);
    } else {
        MsGetChrPos(g_target_id, v80);
        MsGetChrPos(g_caster_id, v90);
        mtx_look_at(m1, v80, v90);
    }
    sceVu0MulMatrix(s1, m1, s1);
    sceVu0TransMatrix(s1, s1, g_reaper_pos);
    m0[0] = g_reaper_scale_vec[0] * 0.00100000005f;
    m0[5] = g_reaper_scale_vec[1] * 0.00100000005f;
    m0[10] = g_reaper_scale_vec[2] * 0.00100000005f;
    sceVu0MulMatrix(s1, s1, m0);
}
