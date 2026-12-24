#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0xAD0];
    u_long128 mAD0[3];
    u_long128 vB00;
    u_long128 mB10[3];
    u_long128 vB40;
    u8 padB50[0x100];
    u_long128 vC50;
    u_long128 vC60;
    u_long128 vC70;
    u_long128 vC80;
    u8 padC90[0x40];
    u_long128 vCD0;
    u8 padCE0[0x1E0];
    s32 wEC0;
    s32 wEC4;
    float fEC8;
    u8 padECC[0x10];
    s32 wEDC;
} Work8A90;

typedef union {
    float f[4];
    u_long128 q;
} QVec;

extern Work8A90 *g_scene;
extern s32 g_caster_motion_seq_done;
extern s32 g_gate_motion_seq_done;

extern void effect_target_get_pos(int, QVec *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, u_long128 *);
extern void effect_target_make_scale_rot_mtx(int, u_long128 *, QVec *);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_visible(int, int);

static __inline__ void copy_q(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void yojimbo_summon_short_init_state(void)
{
    Work8A90 *w = g_scene;
    QVec v0;
    QVec v1;

    effect_target_get_pos(0, &v0, 0);
    copy_q(&w->vCD0, &v0.q);

    v1.f[0] = 0.0f;
    v1.f[1] = effect_target_get_yaw(0);
    v1.f[2] = 0.0f;
    v1.f[3] = 0.0f;
    copy_q(&w->vC50, &v1.q);
    copy_q(&w->vC60, &v0.q);
    effect_target_set_org_mtx(0, w->mAD0);
    effect_target_make_scale_rot_mtx(0, w->mAD0, &v1);
    copy_q(&w->vB00, &w->vC60);

    copy_q(&w->vC70, &v1.q);
    copy_q(&w->vC80, &v0.q);
    effect_target_set_org_mtx(-1, w->mB10);
    effect_target_make_scale_rot_mtx(-1, w->mB10, &v1);
    copy_q(&w->vB40, &w->vC80);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    {
        float fy = v1.f[1];
        w->wEDC = 0;
        *(volatile float *)&w->fEC8 = fy;
        *(volatile s32 *)&w->wEC0 = 0;
        *(volatile s32 *)&w->wEC4 = 0;
        g_caster_motion_seq_done = 1;
        g_gate_motion_seq_done = 1;
    }
}
