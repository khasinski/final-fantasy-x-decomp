#include "model_particle_scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
#include "vu0.h"

extern u8 g_particle_mgr[];

extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

/* Tier-1 MMI quadword vector copy (matches Sony libvu0 inline copy). */
static inline void copyVec128(float *dst, const float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void hellfire_explosion_sparks_update(ParticleModel *s2)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    float v90[4];
    AnimatedParticleSlot *p;
    s32 i;

    if (s2->frame >= 0x15) {
        s2->update = 0;
        return;
    }

    sceVu0UnitMatrix(m00);
    v90[0] = 0.0f;
    v90[1] = 0.0f;
    v90[3] = 1.0f;

    for (i = 0; i < 8 && (p = animated_particle_pool_alloc()) != 0; i++) {
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 0));
        copyVec128(p->pos, s2->position);
        p->pos[1] += op_random(100.0f);
        sceVu0RotMatrixY(m40, m00, op_random(3.1415927f));
        v90[2] = op_random(80.0f);
        sceVu0ApplyMatrix(v80, m40, v90);
        p->pos[0] += v80[0];
        p->pos[2] += v80[2];
        p->velocity[0] = v80[0] * 0.01f + op_random(0.3f);
        p->velocity[1] = op_random(0.3f);
        p->velocity[2] = v80[2] * 0.01f + op_random(0.3f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.05f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.15f;
        p->scaleFactor = 0.5f;
        p->scaleDuration = 0x40;
        p->scaleFrame = 0;
        p->life = 0x40;
        p->colorDuration = 0x40;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }

    if (s2->frame < 0xB) {
        for (i = 0; i < 2 && (p = animated_particle_pool_alloc()) != 0; i++) {
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 5));
            copyVec128(p->pos, s2->position);
            p->pos[1] += op_random(100.0f);
            sceVu0RotMatrixY(m40, m00, op_random(3.1415927f));
            v90[2] = op_random_p(40.0f) + 30.0f;
            sceVu0ApplyMatrix(v80, m40, v90);
            p->pos[0] += v80[0];
            p->pos[2] += v80[2];
            p->velocity[0] = v80[0] * 0.03f + op_random(0.2f);
            p->velocity[1] = op_random(0.2f);
            p->velocity[2] = v80[2] * 0.03f + op_random(0.2f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.02f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.5f;
            p->life = 0x18;
            p->colorDuration = 0xC;
            p->colorFrame = -0xC;
            p->endColor.rgba[3] = 0;
            p->delay = 0;
        }
    }
}
