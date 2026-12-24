#include "vu0.h"
#include "p8_types.h"


typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    float fC8;
    u8 padCC[0x04];
    float fD0;
    float fD4;
    float fD8;
    float fDC;
    float fE0;
    float fE4;
    float fE8;
} Ovl09476Sub;

typedef struct {
    u8 pad00[0x390];
    Ovl09476Sub sub;
    u8 pad47C[0xAF4];
    u_long128 vF70;
    u8 fF80[0x2400];
    float f3380;
} Ovl09476Work_1590;

extern void wakizashi_blade_ribbon_task(P8Task *);
extern u8 g_particle_mgr[];
extern Ovl09476Work_1590 *g_scene;

extern void wakizashi_ribbon_init(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_start(void *, void *, int, int, float, int, int);

void wakizashi_slash_start(void)
{
    Ovl09476Work_1590 *s1 = g_scene;
    Ovl09476Sub *s0 = &s1->sub;
    float ang;

    particle_mgr_start(g_particle_mgr, s0, 3, 4, 0.025f, 0, 0);
    {
        u_long128 *dst = (u_long128 *)&s0->fD0;
        u_long128 *src;
        src = &s1->vF70;
        MMI_COPY_VEC_A3(dst, src);
    }
    s0->fC0 = -0.174532935f;
    ang = s1->f3380 + 3.45575213f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s0->fC4 = ang;
    s0->fC8 = -0.628318548f;
    s0->fD4 -= 22.0f;
    s0->fE0 = 5.0f;
    s0->fE8 = 5.0f;
    wakizashi_ribbon_init(s1->fF80);
    effect_task_enqueue(effect_task_alloc(wakizashi_blade_ribbon_task));
}
