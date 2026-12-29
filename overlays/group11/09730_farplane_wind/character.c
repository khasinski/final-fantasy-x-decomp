#include "common.h"

#include "shared/battle/resident_api.h"
extern void _pppAllFreePObject(void *);
extern struct Chr *g_reaper_chr;
extern u8 g_reaper_motion_cmds;
extern float g_reaper_scale;
extern u8 g_particle_heap_mgr;
extern float g_reaper_rot[4];
extern float g_reaper_scale_vec[4];
extern u8 g_reaper_anchor_mtx;
extern int g_reaper_fade_done;
extern u8 g_reaper_motion_seq;
extern u8 g_reaper_org_mtx;

extern void *g_PppCurrentHeapMgr;

extern void mtx_make_scale_uniform(void *, float);
extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);
extern void effect_sys_motion_seq_update(void *);
struct Chr;

int particle_free_pobject_done(void *object)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(object);
    return 1;
}

#define SHARED_FN reaper_chr_init
#define SHARED_S1 g_reaper_fade_done
#define SHARED_S2 g_reaper_scale_vec
#define SHARED_S3 g_reaper_scale
#define SHARED_S4 g_reaper_rot
#define SHARED_S5 effect_sys_motion_seq_init
#define SHARED_S6 g_reaper_motion_seq
#define SHARED_S7 g_reaper_motion_cmds
#include "families/death_magic/reaper_character_init.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7

int farplane_wind_chr_update(void)
{
    float mat[4][4];

    mtx_make_scale_uniform(mat, g_reaper_scale * 0.00100000005f);
    sceVu0MulMatrix(&g_reaper_org_mtx, &g_reaper_anchor_mtx, mat);
    Ch_SetOrgMatrix(g_reaper_chr, &g_reaper_org_mtx);
    effect_sys_motion_seq_update(&g_reaper_motion_seq);
    return g_reaper_fade_done == 0;
}
