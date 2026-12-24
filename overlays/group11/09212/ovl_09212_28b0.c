#include "vu0.h"
#include "blur_track.h"
#include "model_trail.h"

#include "ovl_resident.h"
#include "externs.h"


int particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void model_trail_init(ModelTrail *trail, TrailRes *resource);

/* Advance Bahamut's spinning approach pose and fade the trailing ring particle. */
void bahamut_summon_approach_spin_step(void)
{
    float rotMtx[4][4];
    u8 *work = g_scene_work;
    u8 *modelMtx = work + 0x9C0;
    u8 *ringPart;
    float *spinYawPtr;
    float ang;
    int shade;

    *(float *)(work + 0xAF0) -= *(float *)(work + 0xAE0);
    *(float *)(work + 0xAF8) -= *(float *)(work + 0xAE8);
    *(float *)(work + 0xAB0) = *(float *)(work + 0xAF0) + op_random(0.1f);
    *(float *)(work + 0xAB8) = *(float *)(work + 0xAF8) + op_random(0.1f);
    effect_target_make_scale_rot_mtx(-1, modelMtx, work + 0xAA0);
    spinYawPtr = (float *)(work + 0xAE4);
    {
        float step = 0.062831856f;
        ang = *(float *)(work + 0xAE4) + step;
    }
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *spinYawPtr = ang;
    sceVu0UnitMatrix(rotMtx);
    sceVu0RotMatrixY(rotMtx, rotMtx, *(float *)(work + 0xAE4));
    sceVu0MulMatrix(modelMtx, modelMtx, rotMtx);
    ringPart = work + 0x5F0;
    *(float *)(ringPart + 0xD0) -= *(float *)(work + 0xAF4);
    *(float *)(ringPart + 0xD8) -= *(float *)(work + 0xAFC);
    shade = *(u16 *)(ringPart + 0x74) - 0x11;
    *(u16 *)(ringPart + 0x74) = shade;
    *(u16 *)(ringPart + 0x72) = shade;
    *(u16 *)(ringPart + 0x70) = shade;
}

/* Spawn Bahamut's emblem burst particle at the summon origin. */
void bahamut_summon_start_emblem_burst(void)
{
    u8 *work = g_scene_work;
    u8 *emblemPart = work + 0x4C0;

    particle_mgr_start(g_particle_mgr, emblemPart, 4, 0, 0, 0, 0.8f);
    {
        u8 *dst = work + 0x590;
        u8 *src = work + 0xAC0;
        MMI_COPY_VEC_A3(dst, src);
    }
    *(float *)(emblemPart + 0xC4) = ((FadeScene *)work)->set.yaw;
}

/* Free the approach ring, start the ascent burst, reinit wing trails, and trigger radial screen blur. */
void bahamut_summon_start_ascent_burst(void)
{
    u8 *work = g_scene_work;
    FadeScene *scene = (FadeScene *)work;
    u8 *burstPart = work + 0x390;
    u8 *origin = work + 0xAC0;
    void *tex;
    ModelTrail *trail;
    BlurTrack *blur;
    int i;

    particle_mgr_free(g_particle_mgr, work + 0x5F0);
    particle_mgr_start(g_particle_mgr, burstPart, 3, 0, 0, 0, 0.8f);
    {
        u8 *dst = work + 0x460;
        MMI_COPY_VEC_A3(dst, origin);
    }
    *(float *)(burstPart + 0xC4) = scene->set.yaw;
    *(float *)(work + 0xAA0) = 0.0f;
    *(float *)(work + 0xAA8) = 0.0f;
    *(float *)(work + 0xAE4) = 15.0f;
    *(float *)(work + 0xAF4) = 0.75f;
    *(float *)(work + 0xAA4) = scene->set.yaw;
    effect_target_make_scale_rot_mtx(-1, work + 0x9C0, work + 0xAA0);
    {
        u8 *dst = work + 0xAB0;
        MMI_COPY_VEC_A3(dst, origin);
    }
    *(float *)(work + 0xAB4) += 100.0f;
    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, tex);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    blur = (BlurTrack *)(work + 0xC40);
    effect_target_set_shade_color(-1, 1.0f, 1.0f, 1.0f, 1);
    blur->onFinish = 0;
    blur->start = 0x50;
    blur->end = 0;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x2D);
}

/* Move Bahamut upward at constant speed during summon ascent. */
void bahamut_summon_rise_step(void)
{
    u8 *work = g_scene_work;
    *(float *)(work + 0xAB4) -= 15.0f;
}

/* Decelerate Bahamut's upward ascent toward the summon hover height. */
void bahamut_summon_decel_rise_step(void)
{
    u8 *work = g_scene_work;
    float speed = *(float *)(work + 0xAE4) - *(float *)(work + 0xAF4);

    *(float *)(work + 0xAE4) = speed;
    *(float *)(work + 0xAB4) -= speed;
}
