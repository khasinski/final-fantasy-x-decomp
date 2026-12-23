#include "three_pass_mesh_state.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern MeshEffect09206 *g_scene_work;
extern P8PppMgr g_particle_mgr;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void effect_target_make_scale_rot_mtx(s32, void *, void *);
void effect_target_set_org_mtx(s32, void *);
void effect_target_set_calc_norm(s32, s32);
void effect_color_flash_start(ColorTrack *, s32);
void effect_zoom_blur_start(Burst *, s32);
void Sg_SetFocus(s32, s32);

void shiva_summon_cloak_burst_start(void) {
    MeshEffect09206 *s3 = g_scene_work;
    P8PObj *s2 = &s3->objects[4];
    float a, b;

    particle_mgr_start(&g_particle_mgr, s2, 0, 0, 0, 0, 0.0007f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    *(s2->rot.f + 1) = s3->heading;
    *(s2->trans.f + 1) -= 15.0f;

    s2 = &s3->objects[5];
    particle_mgr_start(&g_particle_mgr, s2, 0, 0, 0, 0, 0.000525f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    a = s3->heading + 0.785398185f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    *(s2->rot.f + 1) = a;
    *(s2->rot.f + 2) = 0.785398185f;
    *(s2->offset.f) = 15.0f;
    *(s2->trans.f + 1) -= 15.0f;

    s2++;
    particle_mgr_start(&g_particle_mgr, s2, 0, 0, 0, 0, 0.00035f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    b = s3->heading + -0.785398185f;
    if (b > 3.14159274f) {
        b -= 6.28318548f;
    } else if (b < -3.14159274f) {
        b += 6.28318548f;
    }
    *(s2->rot.f + 1) = b;
    *(s2->rot.f + 2) = -0.785398185f;
    *(s2->trans.f + 1) -= 15.0f;
    *(s2->offset.f) = -15.0f;

    if (s3->restorePose == 1) {
        effect_target_make_scale_rot_mtx(-1, s3->transforms[1].r, s3->poses[1].rotation.f);
        copy_vec(s3->poses[1].position.f, s3->restorePosition.f);
    }

    effect_target_set_org_mtx(2, s3->transforms[3].r);
    copy_vec(s3->poses[3].rotation.f, s3->poses[1].rotation.f);
    copy_vec(s3->poses[3].position.f, s3->poses[1].position.f);
    effect_target_make_scale_rot_mtx(2, s3->transforms[3].r, s3->poses[3].rotation.f);
    copy_vec(s3->transforms[3].r[3].f, s3->poses[3].position.f);
    effect_target_set_calc_norm(2, 1);

    {
        ColorTrack *v0 = &s3->flash;
        v0->start[2] = 128;
        v0->start[1] = 128;
        v0->start[0] = 128;
        v0->start[3] = 128;
        v0->end[0] = 128;
        v0->end[1] = 128;
        v0->end[2] = 128;
        v0->blend = 72;
        v0->end[3] = 0;
        v0->delay = 0;
        v0->fix = 0;
        effect_color_flash_start(v0, 24);
    }

    {
        Burst *v0 = &s3->burst;
        v0->color[0] = 128;
        v0->color[1] = 128;
        v0->color[2] = 128;
        v0->color[3] = 48;
        v0->mode = 4;
        v0->scale = 0.05f;
        v0->phase = 0;
        v0->timer = 0;
        v0->start = 0;
        v0->end = 0;
        effect_zoom_blur_start(v0, 50);
    }

    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}
