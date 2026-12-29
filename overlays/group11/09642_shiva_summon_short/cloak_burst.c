#include "scene_work.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "target_api.h"

extern P8PppMgr g_particle_mgr;
extern Scene9642 *g_scene_work;

extern void effect_target_set_org_mtx(int, void *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_zoom_blur_start(Burst *, int);

void shiva_summon_short_cloak_burst_start(void)
{
    Scene9642 *work = g_scene_work;
    P8PObj *emitter;
    float yaw;

    emitter = &work->objects[4];
    particle_mgr_start(&g_particle_mgr, emitter, 0, 0.00069999998f, 0, 0, 0);
    copy_vec4_a3(&emitter->trans.v, &work->emissionPosition.v);
    emitter->rot.v.y = work->heading;
    emitter->trans.v.y -= 15.0f;

    emitter = &work->objects[5];
    particle_mgr_start(&g_particle_mgr, emitter, 0, 0.000525f, 0, 0, 0);
    copy_vec4_a3(&emitter->trans.v, &work->emissionPosition.v);
    {
        float heading = work->heading;
        float f_pi4 = 0.785398185f;
        float angle;
        angle = heading + f_pi4;
        if (angle > 3.14159274f) {
            angle -= 6.28318548f;
        } else if (angle < -3.14159274f) {
            angle += 6.28318548f;
        }
        emitter->rot.v.y = angle;
    }
    {
        float height = 15.0f;
        emitter->rot.v.z = 0.785398185f;
        emitter->trans.v.y -= height;
        emitter->offset.v.x = height;
    }

    emitter++;
    particle_mgr_start(&g_particle_mgr, emitter, 0, 0.00034999999f, 0, 0, 0);
    copy_vec4_a3(&emitter->trans.v, &work->emissionPosition.v);
    yaw = work->heading + -0.785398185f;
    if (yaw > 3.14159274f) {
        yaw -= 6.28318548f;
    } else if (yaw < -3.14159274f) {
        yaw += 6.28318548f;
    }
    emitter->rot.v.y = yaw;
    {
        float y = emitter->trans.v.y;
        float fifteen = 15.0f;
        float roll = -0.785398185f;
        float offset_x = -15.0f;
        y -= fifteen;
        emitter->rot.v.z = roll;
        emitter->trans.v.y = y;
        emitter->offset.v.x = offset_x;
    }

    copy_vec4_a3(&work->poses[1].position.v, &work->restorePosition.v);
    effect_target_set_org_mtx(1, work->transforms[2].r);
    copy_vec4_a3(&work->poses[2].rotation.v, &work->poses[1].rotation.v);
    copy_vec4_a3(&work->poses[2].position.v, &work->poses[1].position.v);
    effect_target_make_scale_rot_mtx(1, work->transforms[2].r, &work->poses[2].rotation.v);
    copy_vec4_a3(&work->transforms[2].r[3].v, &work->poses[2].position.v);
    effect_target_set_calc_norm(1, 1);

    {
        ColorTrack *flash = &work->flash;
        flash->start[2] = 0x80;
        flash->start[1] = 0x80;
        flash->start[0] = 0x80;
        flash->start[3] = 0x80;
        flash->end[0] = 0x80;
        flash->end[1] = 0x80;
        flash->end[2] = 0x80;
        flash->blend = 0x48;
        flash->end[3] = 0;
        flash->delay = 0;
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
