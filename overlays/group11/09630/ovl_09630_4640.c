#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "ovl_resident.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_set_calc_norm(s32, s32);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_zoom_blur_start(Burst *, s32);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void dark_shiva_summon_cloak_burst_start(void) {
    MeshEffect09630 *s3 = g_scene_work;
    P8PObj *s2;
    u8 *v0;
    float ang1;
    float ang2;

    s2 = &s3->objects[4];
    particle_mgr_start(&g_particle_mgr, s2, 0, 0, 0, 0, 0.0007f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    *(s2->rot.f + 1) = s3->heading;
    *(s2->trans.f + 1) -= 15.0f;

    s2 = &s3->objects[5];
    particle_mgr_start(&g_particle_mgr, s2, 0, 0, 0, 0, 0.000525f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    ang1 = s3->heading + 0.7853982f;
    if (ang1 > 3.1415927f) {
        ang1 -= 6.2831855f;
    } else if (ang1 < -3.1415927f) {
        ang1 += 6.2831855f;
    }
    *(s2->rot.f + 1) = ang1;
    *(s2->rot.f + 2) = 0.7853982f;
    *(s2->offset.f) = 15.0f;
    *(s2->trans.f + 1) -= 15.0f;

    s2++;
    particle_mgr_start(&g_particle_mgr, s2, 0, 0, 0, 0, 0.00035f);
    MMI_COPY_VEC_A3(s2->trans.f, s3->emissionPosition.f);
    ang2 = s3->heading + -0.7853982f;
    if (ang2 > 3.1415927f) {
        ang2 -= 6.2831855f;
    } else if (ang2 < -3.1415927f) {
        ang2 += 6.2831855f;
    }
    *(s2->rot.f + 1) = ang2;
    *(s2->rot.f + 2) = -0.7853982f;
    *(s2->trans.f + 1) -= 15.0f;
    *(s2->offset.f) = -15.0f;

    if (s3->restorePose == 1) {
        effect_target_make_scale_rot_mtx(-1, s3->transforms[0].r, s3->poses[0].rotation.f);
        MMI_COPY_VEC_A3(s3->poses[0].position.f, s3->restorePosition.f);
    }

    effect_target_set_org_mtx(2, s3->transforms[2].r);
    MMI_COPY_VEC_A3(s3->poses[2].rotation.f, s3->poses[0].rotation.f);
    MMI_COPY_VEC_A3(s3->poses[2].position.f, s3->poses[0].position.f);
    effect_target_make_scale_rot_mtx(2, s3->transforms[2].r, s3->poses[2].rotation.f);
    MMI_COPY_VEC_A3(s3->transforms[2].r[3].f, s3->poses[2].position.f);
    effect_target_set_calc_norm(2, 1);

    {
        ColorTrack *v0 = &s3->flash;
        v0->start[2] = 0x80;
        v0->start[1] = 0x80;
        v0->start[0] = 0x80;
        v0->start[3] = 0x80;
        v0->end[0] = 0x80;
        v0->end[1] = 0x80;
        v0->end[2] = 0x80;
        v0->end[3] = 0;
        v0->delay = 0;
        v0->blend = 0x48;
        v0->fix = 0;
        effect_color_flash_start(v0, 0x18);
    }

    {
        Burst *v0 = &s3->burst;
        v0->color[0] = 0x80;
        v0->color[1] = 0x80;
        v0->color[2] = 0x80;
        v0->color[3] = 0x30;
        v0->mode = 4;
        v0->scale = 0.05f;
        v0->phase = 0;
        v0->timer = 0;
        v0->start = 0;
        v0->end = 0;
        effect_zoom_blur_start(v0, 0x32);
    }

    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}
