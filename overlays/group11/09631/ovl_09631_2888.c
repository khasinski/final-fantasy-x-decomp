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
    u8 *s3 = g_scene_work;
    CompactFadeScene *scene = (CompactFadeScene *)s3;
    u8 *s1 = s3 + 0x390;
    u8 *s2 = s3 + 0xA60;
    void *tex;
    ModelTrail *trail;
    BlurTrack *s4;
    int i;

    particle_mgr_free(g_particle_mgr, s3 + 0x5F0);
    particle_mgr_start(g_particle_mgr, s1, 3, 0, 0, 0, 0.8f);
    {
        u8 *dst = s3 + 0x460;
        MMI_COPY_VEC_A3(dst, s2);
    }
    *(float *)(s1 + 0xC4) = scene->set.yaw;
    *(float *)(s3 + 0xA40) = 0.0f;
    *(float *)(s3 + 0xA48) = 0.0f;
    *(float *)(s3 + 0xA84) = 15.0f;
    *(float *)(s3 + 0xA94) = 0.75f;
    *(float *)(s3 + 0xA44) = scene->set.yaw;
    effect_target_make_scale_rot_mtx(-1, s3 + 0x980, s3 + 0xA40);
    {
        u8 *dst = s3 + 0xA50;
        MMI_COPY_VEC_A3(dst, s2);
    }
    *(float *)(s3 + 0xA54) += 100.0f;
    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, tex);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    s4 = (BlurTrack *)(s3 + 0xBE0);
    effect_target_set_shade_color(-1, 1, 1.0f, 1.0f, 1.0f);
    s4->onFinish = 0;
    s4->start = 0x50;
    s4->end = 0;
    s4->delay = 0;
    effect_screen_blur_start(s4, 0x2D);
}
