#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_scale_globals.h"
#include "shared/battle/effect_api.h"
extern float g_reaper_org_mtx[16];
extern float g_soul_gather_pos[4];
extern void *g_reaper_chr;
extern int g_reaper_fade_done;

extern void func_01B04890(void *, void *, int);
extern void func_01B05450(void *, float);
extern void func_01B05458(void *, float);

int mega_death_chr_update(void)
{
    float mat0[4][4];
    float mat1[4][4];
    float f;

    func_01B04890(g_reaper_pos, g_reaper_rot, 0);
    func_01B04890(g_soul_gather_pos, 0, 0);
    f = g_reaper_scale;
    g_reaper_scale_vec[0] = f;
    g_reaper_scale_vec[1] = f;
    g_reaper_scale_vec[2] = f;
    g_reaper_scale_vec[3] = 1.0f;
    sceVu0UnitMatrix(g_reaper_org_mtx);
    sceVu0UnitMatrix(mat1);
    sceVu0UnitMatrix(mat0);
    sceVu0RotMatrixY(mat1, mat1, g_reaper_rot[1]);
    sceVu0MulMatrix(g_reaper_org_mtx, mat1, g_reaper_org_mtx);
    sceVu0TransMatrix(g_reaper_org_mtx, g_reaper_org_mtx, g_reaper_pos);
    func_01B05450(g_reaper_org_mtx, 15.0f);
    mat0[0][0] = g_reaper_scale_vec[0] * 0.0010000001f;
    mat0[1][1] = g_reaper_scale_vec[1] * 0.0010000001f;
    mat0[2][2] = g_reaper_scale_vec[2] * 0.0010000001f;
    sceVu0MulMatrix(g_reaper_org_mtx, g_reaper_org_mtx, mat0);
    Ch_SetOrgMatrix(g_reaper_chr, g_reaper_org_mtx);
    effect_sys_motion_seq_update(g_reaper_motion_seq);
    func_01B05458(g_soul_gather_pos, 5.0f);
    return g_reaper_fade_done == 0;
}
