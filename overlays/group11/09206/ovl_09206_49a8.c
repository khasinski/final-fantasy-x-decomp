#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "p8_api.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern MeshEffect09206 *g_scene_work;
extern P8PppMgr g_particle_mgr;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);

/* Spawn Shiva's cloak-burst particles, attach Shiva's prop matrix, and trigger flash plus zoom blur. */
void shiva_summon_cloak_burst_start(void) {
    MeshEffect09206 *work = g_scene_work;
    P8PObj *part = &work->objects[4];
    float yawLeft, yawRight;

    particle_mgr_start(&g_particle_mgr, part, 0, 0, 0, 0, 0.0007f);
    copy_vec(part->trans.f, work->emissionPosition.f);
    *(part->rot.f + 1) = work->heading;
    *(part->trans.f + 1) -= 15.0f;

    part = &work->objects[5];
    particle_mgr_start(&g_particle_mgr, part, 0, 0, 0, 0, 0.000525f);
    copy_vec(part->trans.f, work->emissionPosition.f);
    yawLeft = work->heading + 0.785398185f;
    if (yawLeft > 3.14159274f) {
        yawLeft -= 6.28318548f;
    } else if (yawLeft < -3.14159274f) {
        yawLeft += 6.28318548f;
    }
    *(part->rot.f + 1) = yawLeft;
    *(part->rot.f + 2) = 0.785398185f;
    *(part->offset.f) = 15.0f;
    *(part->trans.f + 1) -= 15.0f;

    part++;
    particle_mgr_start(&g_particle_mgr, part, 0, 0, 0, 0, 0.00035f);
    copy_vec(part->trans.f, work->emissionPosition.f);
    yawRight = work->heading + -0.785398185f;
    if (yawRight > 3.14159274f) {
        yawRight -= 6.28318548f;
    } else if (yawRight < -3.14159274f) {
        yawRight += 6.28318548f;
    }
    *(part->rot.f + 1) = yawRight;
    *(part->rot.f + 2) = -0.785398185f;
    *(part->trans.f + 1) -= 15.0f;
    *(part->offset.f) = -15.0f;

    if (work->restorePose == 1) {
        effect_target_make_scale_rot_mtx(-1, work->transforms[1].r, work->poses[1].rotation.f);
        copy_vec(work->poses[1].position.f, work->restorePosition.f);
    }

    effect_target_set_org_mtx(2, work->transforms[3].r);
    copy_vec(work->poses[3].rotation.f, work->poses[1].rotation.f);
    copy_vec(work->poses[3].position.f, work->poses[1].position.f);
    effect_target_make_scale_rot_mtx(2, work->transforms[3].r, work->poses[3].rotation.f);
    copy_vec(work->transforms[3].r[3].f, work->poses[3].position.f);
    effect_target_set_calc_norm(2, 1);

    {
        ColorTrack *flash = &work->flash;
        flash->start[2] = 128;
        flash->start[1] = 128;
        flash->start[0] = 128;
        flash->start[3] = 128;
        flash->end[0] = 128;
        flash->end[1] = 128;
        flash->end[2] = 128;
        flash->blend = 72;
        flash->end[3] = 0;
        flash->delay = 0;
        flash->fix = 0;
        effect_color_flash_start(flash, 24);
    }

    {
        Burst *burst = &work->burst;
        burst->color[0] = 128;
        burst->color[1] = 128;
        burst->color[2] = 128;
        burst->color[3] = 48;
        burst->mode = 4;
        burst->scale = 0.05f;
        burst->phase = 0;
        burst->timer = 0;
        burst->start = 0;
        burst->end = 0;
        effect_zoom_blur_start(burst, 50);
    }

    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}
