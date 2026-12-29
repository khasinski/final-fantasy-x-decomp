#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern int effect_target_set_calc_norm(s32, s32);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_zoom_blur_start(Burst *, s32);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void dark_shiva_summon_cloak_burst_start(void) {
    MeshEffect09630 *work = g_scene_work;
    P8PObj *emitter;
    float ang1;
    float ang2;

    emitter = &work->objects[4];
    particle_mgr_start(&g_particle_mgr, emitter, 0, 0.0007f, 0, 0, 0);
    copy_vec(emitter->trans.f, work->emissionPosition.f);
    emitter->rot.f[1] = work->heading;
    emitter->trans.f[1] -= 15.0f;

    emitter = &work->objects[5];
    particle_mgr_start(&g_particle_mgr, emitter, 0, 0.000525f, 0, 0, 0);
    copy_vec(emitter->trans.f, work->emissionPosition.f);
    ang1 = work->heading + 0.7853982f;
    if (ang1 > 3.1415927f) {
        ang1 -= 6.2831855f;
    } else if (ang1 < -3.1415927f) {
        ang1 += 6.2831855f;
    }
    emitter->rot.f[1] = ang1;
    emitter->rot.f[2] = 0.7853982f;
    emitter->offset.f[0] = 15.0f;
    emitter->trans.f[1] -= 15.0f;

    emitter++;
    particle_mgr_start(&g_particle_mgr, emitter, 0, 0.00035f, 0, 0, 0);
    MMI_COPY_VEC_A3(emitter->trans.f, work->emissionPosition.f);
    ang2 = work->heading + -0.7853982f;
    if (ang2 > 3.1415927f) {
        ang2 -= 6.2831855f;
    } else if (ang2 < -3.1415927f) {
        ang2 += 6.2831855f;
    }
    *(emitter->rot.f + 1) = ang2;
    *(emitter->rot.f + 2) = -0.7853982f;
    *(emitter->trans.f + 1) -= 15.0f;
    *(emitter->offset.f) = -15.0f;

    if (work->restorePose == 1) {
        effect_target_make_scale_rot_mtx(-1, work->transforms[0].r, work->poses[0].rotation.f);
        MMI_COPY_VEC_A3(work->poses[0].position.f, work->restorePosition.f);
    }

    effect_target_set_org_mtx(2, work->transforms[2].r);
    MMI_COPY_VEC_A3(work->poses[2].rotation.f, work->poses[0].rotation.f);
    MMI_COPY_VEC_A3(work->poses[2].position.f, work->poses[0].position.f);
    effect_target_make_scale_rot_mtx(2, work->transforms[2].r, work->poses[2].rotation.f);
    MMI_COPY_VEC_A3(work->transforms[2].r[3].f, work->poses[2].position.f);
    effect_target_set_calc_norm(2, 1);

    {
        ColorTrack *flash = &work->flash;
        flash->start[2] = 0x80;
        flash->start[1] = 0x80;
        flash->start[0] = 0x80;
        flash->start[3] = 0x80;
        flash->end[0] = 0x80;
        flash->end[1] = 0x80;
        flash->end[2] = 0x80;
        flash->end[3] = 0;
        flash->delay = 0;
        flash->blend = 0x48;
        flash->fix = 0;
        effect_color_flash_start(flash, 0x18);
    }

    {
        Burst *burst = &work->burst;
        burst->color[0] = 0x80;
        burst->color[1] = 0x80;
        burst->color[2] = 0x80;
        burst->color[3] = 0x30;
        burst->mode = 4;
        burst->scale = 0.05f;
        burst->phase = 0;
        burst->timer = 0;
        burst->start = 0;
        burst->end = 0;
        effect_zoom_blur_start(burst, 0x32);
    }

    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}
