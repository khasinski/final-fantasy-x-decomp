#include "model_particle_scene.h"

#include "ovl_resident.h"
#define COPY_VEC(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

typedef struct S33B8Count {
    s32 s00;
    s32 count;
} S33B8Count;

extern ParticleScene9351 *D_01B0E828;
extern S33B8Count D_01B011F0;
extern void D_01B02F58(P8Task *);

extern void func_01B061F8(s32 a0, float *a1, s32 a2);
extern float func_01B06648(s32 a0);
extern float func_01B099F0(float *a0, float *a1);
extern void func_01B09848(float *dst, float *a1, float *a2);
extern float func_01B060D0(s32 a0);
extern void func_01B07468(s32 a0, float (*m)[4]);
extern void func_01B07318(s32 a0, s32 a1);
extern P8Task *func_01B087B8(P8TaskFn);
extern void func_01B08980(P8Task *);
extern void func_01B079E8(s32 a0, void *a1, float *a2);
extern void func_01B09A70(float (*m)[4], float *v);
extern void func_01B06698(s32 a0, s32 a1, s32 a2, float *a3);
extern void func_01B09950(float *a0, float *a1, float *a2);

void func_01B033B8(void)
{
    float v00[4];
    float v10[4];
    ParticleScene9351 *g = D_01B0E828;
    ParticleTarget *e = g->targets;
    s32 n = D_01B011F0.count;
    float max_dist = 0.0f;
    s32 i;
    P8Task *t;

    for (i = 0; i < n; i++, e++) {
        float h;
        float r;
        float v;
        float dist;

        e->motion.done = 1;
        func_01B061F8(i, v00, 0);
        h = func_01B06648(i);
        e->position[1] = v00[1];
        r = func_002B3DB0(5.0f);
        v = (r + 130.0f + (v00[1] - h)) / 59.0f;
        v00[1] = g->ground[1];
        dist = func_01B099F0(v00, g->ground);
        if (dist > max_dist) {
            max_dist = dist;
        }
        e->startRadius = dist;
        e->endRadius = dist;
        func_01B09848(v10, g->ground, v00);
        e->angle = v10[1];
        e->angularVelocity = 0.034906585f;
        e->velocity[0] = 0.0f;
        e->velocity[1] = v * -2.0f;
        e->velocity[2] = 0.0f;
        e->velocity[3] = 0.0f;
        e->acceleration[0] = 0.0f;
        e->acceleration[1] = (v + v) / 59.0f;
        e->acceleration[2] = 0.0f;
        e->acceleration[3] = 0.0f;
        e->rotation[0] = 0.0f;
        e->rotation[1] = func_01B060D0(i);
        e->rotation[2] = 0.0f;
        e->rotation[3] = 0.0f;
        e->scale[0] = 1.0f;
        e->scale[1] = 1.0f;
        e->scale[2] = 1.0f;
        e->remaining = 0x3C;
        e->delay = 8;
        e->slowRotation = 0;
        e->mode = 1;
        e->finished = 0;
        func_01B07468(i, (float (*)[4])e->matrix);
        func_01B07318(i, 0);
    }

    if (max_dist > 35.0f) {
        e = g->targets;
        max_dist = 35.0f / max_dist;
        for (i = 0; i < D_01B011F0.count; i++, e++) {
            e->endRadius *= max_dist;
        }
    }

    t = func_01B087B8(D_01B02F58);
    func_01B08980(t);
    g->targetTask = t;
}

void func_01B03640(void)
{
    float m00[4][4];
    float v40[4];
    ParticleScene9351 *g = D_01B0E828;

    func_01B09848(g->facing, g->offsetPoint, g->origin);
    g->facing[0] = -0.41887903f;
    g->facing[1] = g->heading;
    g->facing[2] = 0.0f;
    func_01B079E8(-1, g->transform, g->facing);
    COPY_VEC(g->transform[3], g->offsetPoint);
    v40[0] = 0.0f;
    v40[1] = 0.0f;
    v40[2] = 120.0f;
    v40[3] = 1.0f;
    func_002DD128(m00);
    func_01B09A70(m00, g->facing);
    func_002DCE08(v40, m00, v40);
    func_002DD020(g->launchPoint, g->offsetPoint, v40);
    g->launchPoint[3] = 1.0f;
    g->transform[3][1] -= 110.0f;
    g->velocity[0] = 0.0f;
    g->velocity[1] = 0.5f;
    g->velocity[2] = 0.0f;
    g->velocity[3] = 0.0f;
    g->acceleration[0] = 0.0f;
    g->acceleration[1] = 0.01f;
    g->acceleration[2] = 0.0f;
    g->acceleration[3] = 0.0f;
    func_00117E58(0x28);
}

void func_01B03778(float *a0)
{
    float v00[4];
    ParticleScene9351 *g = D_01B0E828;

    func_01B06698(-1, 0x5C, 0, a0);
    v00[0] = 0.0f;
    v00[1] = -2.0f;
    v00[2] = -2.0f;
    func_01B09950(g->facing, a0, v00);
}

void func_01B037E0(ParticleModel *a0)
{
    if (a0->frame < 0x3B) {
        func_01B03778(a0->position);
    } else {
        a0->update = 0;
    }
}
