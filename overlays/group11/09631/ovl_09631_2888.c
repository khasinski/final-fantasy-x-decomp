#include "vu0.h"
#include "blur_track.h"
#include "model_trail.h"
#include "externs.h"


void particle_mgr_free(void *a0, void *a1);
int particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
void **particle_mgr_get_shape_anim(void *a0, int a1);
void model_trail_init(ModelTrail *trail, TrailRes *resource);
void effect_target_set_shade_color(int a0, int a1, float f0, float f1, float f2);
void effect_screen_blur_start(BlurTrack *a0, int a1);

void bahamut_summon_start_ascent_burst(void)
{
    CompactFadeScene *scene = g_scene_work;
    FadeActor *burst = &scene->actors[3];
    float *origin = scene->origin;
    void *tex;
    ModelTrail *trail;
    BlurTrack *blur;
    int i;

    particle_mgr_free(g_particle_mgr, &scene->actors[5]);
    particle_mgr_start(g_particle_mgr, burst, 3, 0, 0, 0, 0.8f);
    {
        float *dst = scene->actors[3].position;
        MMI_COPY_VEC_A3(dst, origin);
    }
    burst->rotation[1] = scene->set.yaw;
    scene->angles[0] = 0.0f;
    scene->angles[2] = 0.0f;
    scene->velocity[1] = 15.0f;
    scene->target[1] = 0.75f;
    scene->angles[1] = scene->set.yaw;
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    {
        float *dst = scene->position;
        MMI_COPY_VEC_A3(dst, origin);
    }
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
    blur = &scene->ascentBlur;
    effect_target_set_shade_color(-1, 1, 1.0f, 1.0f, 1.0f);
    blur->onFinish = 0;
    blur->start = 0x50;
    blur->end = 0;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x2D);
}
