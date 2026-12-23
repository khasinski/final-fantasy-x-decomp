#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void spark_death_burst_particles(void)
{
    float m0[4][4];
    float m1[4][4];
    float base[4];
    float off[4];
    float ang;
    AnimatedParticleSlot *p;
    s32 i;

    ang = effect_target_get_yaw(-1);
    effect_target_get_pos(-1, base, 3);

    sceVu0UnitMatrix(&m1[0][0]);
    sceVu0RotMatrixY(&m1[0][0], &m1[0][0], ang);
    off[0] = 8.0f;
    off[2] = 20.0f;
    off[1] = 0.0f;
    off[3] = 0.0f;
    sceVu0ApplyMatrix(off, &m1[0][0], off);
    {
        VU0_ADD_XYZ_INPLACE(base, off);
    }

    sceVu0UnitMatrix(&m0[0][0]);
    m0[2][2] = 1.2f;
    sceVu0RotMatrixY(&m0[0][0], &m0[0][0], ang);

    for (i = 0; i < 28; ) {
        float sc;
        float f;
        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        i++;
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = op_random_p(30.0f) + 15.0f;
        off[3] = 0.0f;
        sceVu0UnitMatrix(&m1[0][0]);
        sceVu0RotMatrixY(&m1[0][0], &m1[0][0], op_random(3.14159274f));
        sceVu0MulMatrix(&m1[0][0], &m0[0][0], &m1[0][0]);
        sceVu0ApplyMatrix(off, &m1[0][0], off);
        sc = op_random_p(0.02f);
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        p->pos[0] = base[0] + off[0];
        p->pos[1] = base[1] - 8.0f;
        p->pos[2] = base[2] + off[2];
        p->pos[3] = 1.0f;
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -op_random_p(0.02f);
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->velocity[0] = off[0] * sc;
        p->velocity[1] = 0.0f;
        p->velocity[2] = off[2] * sc;
        p->angle = op_random(3.14159274f);
        f = op_random_p(0.5f) + 1.0f;
        p->startColor.rgba[3] = 96;
        p->endColor.rgba[3] = 0;
        p->life = 32;
        p->colorDuration = 32;
        p->baseScale = f * 0.5f;
    }
}
