#include "scene.h"
#include "vu0.h"

extern void func_01B071D8(P8PObj *);

void func_01B05C40(void) {
    func_01B0A388(&D_01B0DEB0, &D_01B0DF78->objects[13]);
}

void func_01B05C58(void) {
    P8PppMgr *d;
    FlightScene *s = D_01B0DF78;
    P8PObj *w = &s->objects[5];

    d = &D_01B0DEB0;
    func_01B09F18(d, w, 5, 0, 0, 0, 0.4f);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -5.0f;

    w = &s->objects[33];
    func_01B09F18(d, w, 0x21, 0, 0, 0, 0.08f);
    w->rot.v.y = s->yaw;
    w->on_tick = func_01B071D8;
}

void func_01B05D38(void) {
    FlightScene *s = D_01B0DF78;
    P8PObj *w = &s->objects[16];

    func_01B09F18(&D_01B0DEB0, w, 0x10, 0, 0, 0, 0.2f);
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&w->trans), "r"(&s->origin) : "$7", "memory");
    /* DEBT(ORDER): Keep the origin address live through the particle store. */
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&w->trans), "r"(&s->origin) : "memory");
    w->rot.v.y = s->yaw;
    w->offset.v.z = -17.0f;
}
