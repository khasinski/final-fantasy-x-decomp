#include "common.h"
#include "ovl_resident.h"

typedef struct {
    int w00;
    int count;
} Info968;

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    float vecD0[4];
} Sub720_09650_26b0;

typedef struct {
    u8 pad00[0x720];
    Sub720_09650_26b0 sub720;
    u8 pad800[0x5520];
    u8 sub5D20[0x40];
    u8 sub5D60[0x518];
    float f6278;
} OvlState_09650_26b0;

extern Info968 g_targets;
extern u8 g_particle_mgr[];
extern OvlState_09650_26b0 *g_scene_work;

extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_target_set_motion_speed(int, int);
extern void effect_target_set_shade_color(int, float, float, float, int);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void diamond_dust_short_gray_fade_in(void)
{
    OvlState_09650_26b0 *s = g_scene_work;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(s->sub5D20, 0x14, 0, 1.0f, 0.5f);
}

void diamond_dust_get_hand_pos(void *a0)
{
    effect_target_get_bone_pos(-1, 0x8A, 0, a0);
}

void diamond_dust_targets_tint_ice_fast(void)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 0.7f, 0.7f, 1.4f, 1);
    }
}

void diamond_dust_targets_thaw_fade_out(void)
{
    OvlState_09650_26b0 *s = g_scene_work;
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 0x3C);
    }
    effect_screen_fade_gray_start(s->sub5D60, 0x1E, 0x32, 0.5f, 1.0f);
}

void diamond_dust_targets_freeze_stop(void)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_motion_speed(i, 0);
    }
}

void diamond_dust_targets_resume_motion(void)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_motion_speed(i, -1);
    }
}

void diamond_dust_snap_spark_start(void)
{
    OvlState_09650_26b0 *s = g_scene_work;
    Sub720_09650_26b0 *m = &s->sub720;
    float ang;

    particle_mgr_start(g_particle_mgr, m, 6, 0, 0, 0, 0.015f);
    diamond_dust_get_hand_pos(m->vecD0);
    m->fC0 = 0.7853982f;
    ang = s->f6278 + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    m->fC4 = ang;
    m->vecD0[1] -= 0.5f;
}
