#include "common.h"

typedef struct {
    u8 pad000[0xCD0];
    u_long128 vCD0;
    u8 padCE0[0x1E8];
    float fEC8;
    u8 padECC[0x8];
    s32 wED4;
} Work8A90_09644_1620;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    u_long128 vD0;
} EffObj_09644_1620;

extern Work8A90_09644_1620 *g_scene;
extern u8 g_particle_mgr[];

extern EffObj_09644_1620 *particle_obj_pool_alloc(void);
extern int particle_mgr_start(void *, EffObj_09644_1620 *, int, int, int, int, float);

#define SHARED_FN copy_q
#include "shared/copy_q_09474.inc.c"
#undef SHARED_FN

void yojimbo_summon_petals_loop_task(void)
{
    Work8A90_09644_1620 *w = g_scene;
    EffObj_09644_1620 *e;

    if (--w->wED4 > 0) {
        return;
    }
    w->wED4 = 100;

    e = particle_obj_pool_alloc();
    if (e != 0) {
        particle_mgr_start(g_particle_mgr, e, 1, 0, 0, 0, 0.01f);
        copy_q(&e->vD0, &w->vCD0);
        e->fC4 = w->fEC8;

        e = particle_obj_pool_alloc();
        if (e != 0) {
            particle_mgr_start(g_particle_mgr, e, 0, 0, 0, 0, 0.02f);
            copy_q(&e->vD0, &w->vCD0);
            e->fC4 = w->fEC8;
        }
    }
}
