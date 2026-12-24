#include "blur_track.h"
#include "particle_shake.h"
#include "common.h"
#include "vu0.h"
#include "externs.h"


void Sg_SetFocus(int a0, int a1);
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
    u8 *s0;
    u8 *s2;
    u8 *s3;
    BlurTrack *v0;
    ParticleShake *q;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    s0 = g_scene_work;
    s2 = s0 + 0x260;
    s3 = s0 + 0xA60;
    particle_mgr_free(g_particle_mgr, s0 + 0x720);
    particle_mgr_free(g_particle_mgr, s0 + 0x850);
    *(float *)(s0 + 0xA44) = *(float *)(s0 + 0x3148);
    *(float *)(s0 + 0xA54) = *(float *)(s0 + 0xA64);
    effect_target_make_scale_rot_mtx(-1, s0 + 0x980, s0 + 0xA40);
    particle_mgr_start(g_particle_mgr, s2, 2, 0x15, 0, 0, 0.15f);
    copy_vec(s0 + 0x330, s3);
    *(float *)(s2 + 0xC4) = *(float *)(s0 + 0x3148);
    *(float *)(s2 + 0xD4) = *(float *)(s0 + 0xA54) - 120.0f;
    particle_mgr_start(g_particle_mgr, s0, 0, 0x3A, 0, 0, 0.22500001f);
    copy_vec(s0 + 0xD0, s3);
    *(float *)(s0 + 0xC4) = *(float *)(s0 + 0x3148);
    *(float *)(s0 + 0xD4) -= 1.0f;
    v0 = (BlurTrack *)(s0 + 0xBFC);
    v0->onFinish = 0;
    v0->start = 0x28;
    v0->delay = 0x28;
    v0->end = 0;
    effect_screen_blur_start(v0, 0x96);
    q = (ParticleShake *)(s0 + 0xC18);
    effect_screen_shake_start(q, 0x1E);
    q->curve[0][0] = 1.0f;
    q->curve[0][1] = 1.0f;
    q->curve[1][0] = 4.0f;
    q->curve[1][1] = 2.0f;
    q->delay = 0x3A;
    q->curve[0][2] = 0.0f;
    q->curve[1][2] = 0.0f;
    q->flags |= 3;
    effect_set_map_draw_group2(1);
}
