#include "trail_scene.h"
#include "vu0.h"

void func_01B03380(void) {
    func_01B07828(&D_01B0B2D0, &D_01B0B398->objects[16]);
}

void func_01B03398(void) {
    P8PppMgr *d;
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[6];

    d = &D_01B0B2D0;
    func_01B07360(d, w, 6, 0, 0, 0, 0.4f);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -5.0f;

    w = &s->objects[34];
    func_01B07360(d, w, 0x22, 0, 0, 0, 0.08f);
    w->rot.v.y = s->yaw;
    w->on_tick = func_01B046A8;
}

void func_01B03478(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[17];

    func_01B07360(&D_01B0B2D0, w, 0x11, 0, 0, 0, 0.2f);
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&w->trans), "r"(&s->origin) : "$7", "memory");
    TRAIL_SQ_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -17.0f;
}
