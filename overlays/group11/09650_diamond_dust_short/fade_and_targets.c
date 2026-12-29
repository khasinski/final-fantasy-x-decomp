#include "common.h"
#include "shared/battle/resident_api.h"
#include "group11/09209_diamond_dust/diamond_dust_scene_work.h"
#include "shared/target/effect_target_table.h"

extern EffectTargetTable g_targets;
extern u8 g_particle_mgr[];

extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_target_set_motion_speed(int, int);
extern void effect_target_set_shade_color(int, float, float, float, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, int);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);

void diamond_dust_short_gray_fade_in(void)
{
    DiamondDustWork *work = g_scene_work;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&work->fades[0], 1.0f, 0.5f, 0x14, 0);
}

void diamond_dust_get_hand_pos(void *out_pos)
{
    effect_target_get_bone_pos(-1, 0x8A, 0, out_pos);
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
    DiamondDustWork *work = g_scene_work;
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 0x3C);
    }
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 0x1E, 0x32);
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
    DiamondDustWork *work = g_scene_work;
    P8PObj *spark = &work->particles[6];
    float ang;

    particle_mgr_start(g_particle_mgr, spark, 6, 0.015f, 0, 0, 0);
    diamond_dust_get_hand_pos(spark->trans.f);
    spark->rot.v.x = 0.7853982f;
    ang = work->yaw + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    spark->rot.v.y = ang;
    spark->trans.v.y -= 0.5f;
}
