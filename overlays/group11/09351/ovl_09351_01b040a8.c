#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

extern ParticleScene9351 *D_01B0E828;
extern ParticleModel D_01B0DA90[];
extern void D_01B03EA8(ParticleImpactModel *);

extern void func_01B08B18(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, float f0);
extern void func_01B0C1C8(ParticleImpactModel *a0, s32 a1, float f0);
extern void func_01B08F88(void *a0, void *a1);
extern void func_01B08838(P8Task *a0);
extern void func_01B06698(s32 a0, s32 a1, s32 a2, float *a3);
extern AnimatedParticleSlot *func_01B0CD08(void);
extern ShapeAnimation **func_01B090A8(void *a0, s32 a1);
extern void func_01B09EE0(ShapePlayer *, ShapeAnimation *);

void func_01B040A8(void)
{
    ParticleScene9351 *g = D_01B0E828;
    ParticleImpactModel *big = &g->impactModel;
    s32 n;
    s32 i;
    ParticleTarget *e;

    func_01B08B18(D_01B0D6B8, big, 9, 0, 0, 0, 0.06000000238418579f);
    COPY_VEC(big->model.position, g->launchPoint);
    {
        /* DEBT(REG): Keep dst in $4 for the vector store. */
        register void *dst __asm__("$4") = big->target;
        /* DEBT(REG): Keep src in $3 for the vector load. */
        register void *src __asm__("$3");
        float c0 = g->facing[0];
        big->model.pitch = c0;
        src = g->origin;
        /* DEBT(ORDER): Materialize the source address before the vector copy. */
        __asm__("" : "+r"(src) : "r"(dst), "f"(c0));
        big->model.heading = g->facing[1];
        COPY_VEC(dst, src);
    }
    big->resources = D_01B0D6B8;
    big->state = 0;
    big->field394 = 0;
    big->field398 = 0;
    big->flags = 0;
    big->callback = D_01B03EA8;
    func_01B0C1C8(big, 1, 12.0f);

    n = D_01B011F4;
    e = g->targets;
    for (i = 0; i < n; i++, e++) {
        e->scale[2] = 0.75f;
        e->scale[1] = 0.75f;
        e->scale[0] = 0.75f;
    }
}

void func_01B041B0(void)
{
    D_01B0DA90[0].flags |= 1;
}

void func_01B041C8(void)
{
    D_01B0DA90[0].modelScale[3] = 0.18f;
    D_01B0DA90[0].modelScale[2] = 0.18f;
    D_01B0DA90[0].modelScale[1] = 0.18f;
    D_01B0DA90[0].modelScale[0] = 0.18f;
    D_01B0DA90[0].flags &= ~1;
}

void func_01B04200(void)
{
    ParticleScene9351 *g = D_01B0E828;
    ParticleModel *it0 = &D_01B0DA90[0];
    ParticleModel *it1 = &D_01B0DA90[1];

    func_01B08F88(D_01B0D6B8, it0);
    func_01B08B18(D_01B0D6B8, it1, 4, 0, 0, 0, 0.18f);
    {
        /* DEBT(REG): Keep src in $3 for the vector load. */
        register void *src __asm__("$3") = it0->position;
        /* DEBT(ORDER): Materialize the source address before the vector copy. */
        __asm__("" : "+r"(src));
        COPY_VEC(it1->position, src);
    }
    it1->heading = g->heading;
}

void func_01B042A0(P8Task *a0)
{
    float pts[4][4];
    float (*pt)[4];
    float floor_y;
    s32 i;

    if (a0->arg.half[0] > 0) {
        a0->arg.half[0]--;
        return;
    }
    a0->arg.half[1]--;
    if (a0->arg.half[1] <= 0) {
        func_01B08838(a0);
        return;
    }

    func_01B06698(-1, 0x11, 0, pts[0]);
    func_01B06698(-1, 0x37, 0, pts[1]);
    func_01B06698(-1, 0x92, 0, pts[2]);
    func_01B06698(-1, 0xA3, 0, pts[3]);
    floor_y = func_01B06648(-1) - 2.0f;

    pt = pts;
    for (i = 0; i < 2; pt++, i++) {
        AnimatedParticleSlot *p;
        if ((*pt)[1] < floor_y) {
            continue;
        }
        p = func_01B0CD08();
        if (p == 0) {
            break;
        }
        func_01B09EE0(&p->animation, *func_01B090A8(D_01B0D6B8, 2));
        COPY_VEC(p->pos, *pt);
        p->pos[0] += func_002B3DB0(1.0f);
        p->pos[1] = floor_y - 1.0f;
        p->pos[2] += func_002B3DB0(1.0f);
        p->velocity[0] = func_002B3DB0(0.15f);
        p->velocity[1] = func_002B3DB0(0.04f) + -0.08f;
        p->velocity[2] = func_002B3DB0(0.15f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0001f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        {
            float sz = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
            p->delay = 0;
            p->life = 0x20;
            p->colorDuration = 0x20;
            p->endColor.rgba[3] = 0;
            p->baseScale = sz;
        }
    }
}
