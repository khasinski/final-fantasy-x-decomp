#include "particle_projectile.h"
/* 09304 hit-impact spawner (280 B, 09304 @ 0x01B00E78). */

#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern P8PObj g_slots_6c20[];
extern void g_data_4210(P8PObj *);
extern P8PppMgr g_mgr_7258;
extern u8 g_buf_7210[];
extern u8 g_data_0570[];

extern P8PObj *func_01B03C70(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);

void ovl_09304_0e78(ParticleProjectile *o)
{
    P8PObj *s = &g_slots_6c20[o->index];
    P8PObjFn extra = o->index == 0 ? g_data_4210 : 0;
    float ang;

    func_01B03C70(&g_mgr_7258, s, 0, 0, 0, extra, 0.12f);
    sceVu0CopyVector(s->trans.f, o->target);
    ang = o->object.rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(s->rot.f + 1) = ang;
    if (o->index == 0) {
        func_01B033F8(g_buf_7210, g_buf_c960, g_data_0570);
        s->attachment = g_buf_7210;
    }
}
