#include "scene.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "externs.h"

extern P8PppMgr g_particle_mgr;
extern Scene9642 *g_scene_work;

extern void effect_target_set_org_mtx(int, void *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_zoom_blur_start(Burst *, int);

void shiva_summon_short_cloak_burst_start(void)
{
    Scene9642 *w = g_scene_work;
    P8PObj *p;
    float a;

    p = &w->objects[4];
    particle_mgr_start(&g_particle_mgr, p, 0, 0, 0, 0, 0.00069999998f);
    copy_vec4_a3(&p->trans.v, &w->emissionPosition.v);
    p->rot.v.y = w->heading;
    p->trans.v.y -= 15.0f;

    p = &w->objects[5];
    particle_mgr_start(&g_particle_mgr, p, 0, 0, 0, 0, 0.000525f);
    copy_vec4_a3(&p->trans.v, &w->emissionPosition.v);
    {
        float f_d48 = w->heading;
        float f_pi4 = 0.785398185f;
        float angle;
        angle = f_d48 + f_pi4;
        if (angle > 3.14159274f) {
            angle -= 6.28318548f;
        } else if (angle < -3.14159274f) {
            angle += 6.28318548f;
        }
        p->rot.v.y = angle;
    }
    {
        float f15 = 15.0f;
        p->rot.v.z = 0.785398185f;
        p->trans.v.y -= f15;
        p->offset.v.x = f15;
    }

    p++;
    particle_mgr_start(&g_particle_mgr, p, 0, 0, 0, 0, 0.00034999999f);
    copy_vec4_a3(&p->trans.v, &w->emissionPosition.v);
    a = w->heading + -0.785398185f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    p->rot.v.y = a;
    {
        float y = p->trans.v.y;
        float fifteen = 15.0f;
        float roll = -0.785398185f;
        float offset_x = -15.0f;
        y -= fifteen;
        p->rot.v.z = roll;
        p->trans.v.y = y;
        p->offset.v.x = offset_x;
    }

    copy_vec4_a3(&w->poses[1].position.v, &w->restorePosition.v);
    effect_target_set_org_mtx(1, w->transforms[2].r);
    copy_vec4_a3(&w->poses[2].rotation.v, &w->poses[1].rotation.v);
    copy_vec4_a3(&w->poses[2].position.v, &w->poses[1].position.v);
    effect_target_make_scale_rot_mtx(1, w->transforms[2].r, &w->poses[2].rotation.v);
    copy_vec4_a3(&w->transforms[2].r[3].v, &w->poses[2].position.v);
    effect_target_set_calc_norm(1, 1);

    {
        ColorTrack *s9a0 = &w->flash;
        s9a0->start[2] = 0x80;
        s9a0->start[1] = 0x80;
        s9a0->start[0] = 0x80;
        s9a0->start[3] = 0x80;
        s9a0->end[0] = 0x80;
        s9a0->end[1] = 0x80;
        s9a0->end[2] = 0x80;
        s9a0->blend = 0x48;
        s9a0->end[3] = 0;
        s9a0->delay = 0;
        s9a0->fix = 0;
        effect_color_flash_start(s9a0, 0x18);
    }

    {
        Burst *sc00 = &w->burst;
        sc00->color[0] = 0x80;
        sc00->color[1] = 0x80;
        sc00->color[2] = 0x80;
        sc00->color[3] = 0x30;
        sc00->mode = 4;
        sc00->scale = 0.05f;
        sc00->phase = 0;
        sc00->timer = 0;
        sc00->start = 0;
        sc00->end = 0;
        effect_zoom_blur_start(sc00, 0x32);
    }

    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}
