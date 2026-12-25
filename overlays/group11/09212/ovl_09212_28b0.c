#include "vu0.h"
#include "blur_track.h"
#include "model_trail.h"

#include "ovl_resident.h"
#include "externs.h"



/* Advance Bahamut's spinning approach pose and fade the trailing ring particle. */
void bahamut_summon_approach_spin_step(void)
{
    float rotMtx[4][4];
    FadeScene *scene = (FadeScene *)g_scene_work;
    FadeActor *ringPart;
    float *spinYawPtr;
    float ang;
    int shade;

    scene->target[0] -= scene->velocity[0];
    scene->target[2] -= scene->velocity[2];
    scene->position[0] = scene->target[0] + op_random(0.1f);
    scene->position[2] = scene->target[2] + op_random(0.1f);
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    spinYawPtr = &scene->velocity[1];
    {
        float step = 0.062831856f;
        ang = scene->velocity[1] + step;
    }
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *spinYawPtr = ang;
    sceVu0UnitMatrix(rotMtx);
    sceVu0RotMatrixY(rotMtx, rotMtx, scene->velocity[1]);
    sceVu0MulMatrix(scene->model, scene->model, rotMtx);
    ringPart = &scene->actors[5];
    ringPart->position[0] -= scene->target[1];
    ringPart->position[2] -= scene->target[3];
    shade = (u16)ringPart->channels[2] - 0x11;
    ringPart->channels[2] = shade;
    ringPart->channels[1] = shade;
    ringPart->channels[0] = shade;
}

/* Spawn Bahamut's emblem burst particle at the summon origin. */
void bahamut_summon_start_emblem_burst(void)
{
    FadeScene *scene = (FadeScene *)g_scene_work;
    FadeActor *emblemPart = &scene->actors[4];

    particle_mgr_start(g_particle_mgr, emblemPart, 4, 0.8f, 0, 0, 0);
    MMI_COPY_VEC_A3(emblemPart->position, scene->origin);
    emblemPart->rotation[1] = scene->set.yaw;
}

/* Free the approach ring, start the ascent burst, reinit wing trails, and trigger radial screen blur. */
void bahamut_summon_start_ascent_burst(void)
{
    FadeScene *scene = (FadeScene *)g_scene_work;
    FadeActor *burstPart = &scene->actors[3];
    float *origin = scene->origin;
    void *tex;
    ModelTrail *trail;
    BlurTrack *blur;
    int i;

    particle_mgr_free(g_particle_mgr, &scene->actors[5]);
    particle_mgr_start(g_particle_mgr, burstPart, 3, 0.8f, 0, 0, 0);
    MMI_COPY_VEC_A3(burstPart->position, origin);
    burstPart->rotation[1] = scene->set.yaw;
    scene->angles[0] = 0.0f;
    scene->angles[2] = 0.0f;
    scene->velocity[1] = 15.0f;
    scene->target[1] = 0.75f;
    scene->angles[1] = scene->set.yaw;
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    MMI_COPY_VEC_A3(scene->position, origin);
    scene->position[1] += 100.0f;
    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, tex);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    blur = &scene->blurs[0];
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
    FadeScene *scene = (FadeScene *)g_scene_work;
    scene->position[1] -= 15.0f;
}

/* Decelerate Bahamut's upward ascent toward the summon hover height. */
void bahamut_summon_decel_rise_step(void)
{
    FadeScene *scene = (FadeScene *)g_scene_work;
    float speed = scene->velocity[1] - scene->target[1];

    scene->velocity[1] = speed;
    scene->position[1] -= speed;
}
