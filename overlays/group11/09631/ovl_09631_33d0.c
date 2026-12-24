#include "blur_track.h"
#include "particle_shake.h"
#include "common.h"
#include "vu0.h"
#include "externs.h"
#include "ovl_resident.h"


void particle_mgr_free(void *a0, void *a1);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
int particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_screen_blur_start(BlurTrack *a0, int a1);
void effect_screen_shake_start(ParticleShake *a0, int a1);
void effect_set_map_draw_group2(int a0);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void dark_bahamut_summon_landing_impact_start(void)
{
    CompactFadeScene *scene;
    FadeActor *impact;
    float *origin;
    BlurTrack *blur;
    ParticleShake *shake;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    scene = g_scene_work;
    impact = &scene->actors[2];
    origin = scene->origin;
    particle_mgr_free(g_particle_mgr, &scene->actors[6]);
    particle_mgr_free(g_particle_mgr, &scene->actors[7]);
    scene->angles[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1];
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    particle_mgr_start(g_particle_mgr, impact, 2, 0x15, 0, 0, 0.15f);
    copy_vec(scene->actors[2].position, origin);
    impact->rotation[1] = scene->set.yaw;
    impact->position[1] = scene->position[1] - 120.0f;
    particle_mgr_start(g_particle_mgr, &scene->actors[0], 0, 0x3A, 0, 0, 0.22500001f);
    copy_vec(scene->actors[0].position, origin);
    scene->actors[0].rotation[1] = scene->set.yaw;
    scene->actors[0].position[1] -= 1.0f;
    blur = &scene->landingBlur;
    blur->onFinish = 0;
    blur->start = 0x28;
    blur->delay = 0x28;
    blur->end = 0;
    effect_screen_blur_start(blur, 0x96);
    shake = &scene->shake;
    effect_screen_shake_start(shake, 0x1E);
    shake->curve[0][0] = 1.0f;
    shake->curve[0][1] = 1.0f;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->delay = 0x3A;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
    effect_set_map_draw_group2(1);
}
