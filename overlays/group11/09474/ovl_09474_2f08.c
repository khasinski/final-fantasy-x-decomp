#include "p8_types.h"

typedef struct {
    u8 pad000[0xCD0];
    u_long128 vCD0;
    u8 padCE0[0x1E0];
    P8Task *pEC0;
    u8 padEC4[0x4];
    float fEC8;
    u8 padECC[0x8];
    s32 wED4;
} WorkA480;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    u_long128 vD0;
} EffObj_09474_2f08;

extern WorkA480 *D_01B0A480;
extern u8 D_01B0A2F8[];

extern EffObj_09474_2f08 *particle_obj_pool_alloc(void);
extern void particle_mgr_start(void *, EffObj_09474_2f08 *, int, int, int, int, float);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

#define SHARED_FN copy_q
#include "shared/copy_q_09474.inc.c"
#undef SHARED_FN

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    WorkA480 *w = D_01B0A480;
    EffObj_09474_2f08 *e;

    if (--w->wED4 > 0) {
        return;
    }
    w->wED4 = 100;

    e = particle_obj_pool_alloc();
    if (e != 0) {
        particle_mgr_start(D_01B0A2F8, e, 1, 0, 0, 0, 0.01f);
        copy_q(&e->vD0, &w->vCD0);
        e->fC4 = w->fEC8;

        e = particle_obj_pool_alloc();
        if (e != 0) {
            particle_mgr_start(D_01B0A2F8, e, 0, 0, 0, 0, 0.02f);
            copy_q(&e->vD0, &w->vCD0);
            e->fC4 = w->fEC8;
        }
    }
}

void yojimbo_summon_petals_loop_start(void)
{
    WorkA480 *s2 = D_01B0A480;
    P8Task *s0;

    s2->wED4 = 1;
    s0 = effect_task_alloc(yojimbo_summon_petals_loop_task);
    s0->group = 1;
    effect_task_enqueue(s0);
    s2->pEC0 = s0;
}

void yojimbo_summon_petals_loop_stop(void)
{
    WorkA480 *s0 = D_01B0A480;

    if (s0->pEC0 != 0) {
        effect_task_free(s0->pEC0);
        s0->pEC0 = 0;
    }
}
