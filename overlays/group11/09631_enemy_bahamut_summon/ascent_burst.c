#include "vu0.h"
#include "particle_manager.h"
#include "scene_work.h"

int particle_mgr_free(void *mgr, void *particle);
void *particle_mgr_start(void *mgr, void *particle, int index, float scale, int delay, int trigger, void *onFrame);
void effect_target_make_scale_rot_mtx(int idx, void *dst, void *angles);
void **particle_mgr_get_shape_anim(void *mgr, int index);
void model_trail_init(ModelTrail *trail, TrailRes *resource);
void effect_target_set_shade_color(int idx, float red, float green, float blue, int frames);
void effect_screen_blur_start(BlurTrack *track, int frames);

void bahamut_summon_start_ascent_burst(void)
{
    DarkBahamutWork *scene = g_scene_work;
    FadeActor *burst = &scene->actors[3];
    void *tex;
    ModelTrail *trail;
    BlurTrack *blur;
    int i;

    particle_mgr_free(g_particle_mgr, &scene->actors[5]);
    particle_mgr_start(g_particle_mgr, burst, 3, 0.8f, 0, 0, 0);
    MMI_COPY_VEC_A3(burst->position, scene->origin);
    burst->rotation[1] = scene->set.yaw;
    scene->angles[0] = 0.0f;
    scene->angles[2] = 0.0f;
    scene->velocity[1] = 15.0f;
    scene->target[1] = 0.75f;
    scene->angles[1] = scene->set.yaw;
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    MMI_COPY_VEC_A3(scene->position, scene->origin);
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
