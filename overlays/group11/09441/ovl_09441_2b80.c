#include "scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern void effect_apply_damage_all(P8PObj *);

void tornado_burst_impact_start(void) {
    SceneWork_09441 *s = g_scene;
    P8PObj *obj;
    ColorTrack *p;
    float c04;

    particle_mgr_free(&g_particle_mgr, &s->objects[0]);
    c04 = 0.04f;

    obj = &s->objects[1];
    particle_mgr_start(&g_particle_mgr, obj, c04, 1, 0, 0, 0);
    copy_vec(s->objects[1].trans.f, s->center);
    obj->rot.v.y = s->targetYaw;
    *(obj->trans.f + 1) -= 0.5f;

    obj = &s->objects[3];
    particle_mgr_start(&g_particle_mgr, obj, c04, 3, 0, 0, effect_apply_damage_all);
    copy_vec(s->objects[3].trans.f, s->center);
    obj->rot.v.y = s->targetYaw;
    *(obj->trans.f + 1) -= 0.5f;

    p = &s->colors[0];
    p->start[2] = 0xFF;
    p->start[1] = 0xFF;
    p->start[0] = 0xFF;
    p->start[3] = 0x80;
    p->end[0] = 0xFF;
    p->end[1] = 0xFF;
    p->end[2] = 0xFF;
    p->end[3] = 0;
    p->delay = 0;
    p->blend = 0x48;
    p->fix = 0;
    effect_color_flash_start(p, 0x1E);
}
