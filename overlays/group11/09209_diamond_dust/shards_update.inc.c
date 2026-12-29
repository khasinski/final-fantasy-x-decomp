/* The includer defines SHARD_WORK_TYPE, a type with focus, shards and damageDelay, or only SHARD_COUNTDOWN_OFFSET. */
#include "shared/particle/animated/animated_particle_slot.h"
#include "ice_shard.h"
#include "ffx/types.h"
#include "vu0.h"
#include "shared/math/effect_interpolation.h"
#include "ffx/oef2.h"
#ifndef SHARD_WORK_TYPE
#include "shared/battle/effect_types.h"
typedef struct {
    u8 pad0000[0x9F0];
    P8Vec focus;            /* 0x09F0 */
    IceShard shards[100];   /* 0x0A00 */
    u8 pad5B40[SHARD_COUNTDOWN_OFFSET - 0x5B40];
    int damageDelay;
} ShardWork;
#define SHARD_WORK_TYPE ShardWork
#endif
typedef float Matrix[4][4];
extern SHARD_WORK_TYPE *SHARD_WORK;
struct Oef2Hdr;
extern struct Oef2Hdr SHARD_RESOURCES;
extern u8 PARTICLE_MATERIALS[];
extern void SET_TIMER(int, int), BEGIN_SHARDS(void), END_SHARDS(void);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void sceVu0UnitMatrix(Matrix), sceVu0RotMatrixZ(Matrix, Matrix, float), sceVu0RotMatrixX(Matrix, Matrix, float),
    sceVu0RotMatrixY(Matrix, Matrix, float);
struct OmdH;
extern void DRAW_SHARD(struct OmdH *, struct OmdH *, Matrix, Matrix, u64, u64, int, int, int, int, float, float);
extern int rand(void);
extern float op_random(float), op_random_p(float);
extern AnimatedParticleSlot *ALLOC_PARTICLE(void);
extern ShapeAnimation **GET_MATERIAL(void *, int);
extern void INIT_MATERIAL(ShapePlayer *, ShapeAnimation *);
static inline void add(float *sum, const float *a, const float *b)
{
    VU0_ADD_XYZ(sum, a, b);
}
static inline float wrap(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}
static inline void wrapUV(float *coord, float step, float max)
{
    *coord += step;
    if (*coord > max)
        *coord -= 1.f;
    else if (*coord < 1.f)
        *coord += 1.f;
}
static inline float lerp(float a, float b, float t)
{
    return (1.f - t) * a + t * b;
}
static inline float sizeOf(IceShard *shard)
{
    return lerp(.5f, 1.f, (float)shard->scaleLeft / (float)shard->scaleDuration);
}
void UPDATE_SHARDS(void)
{
    SHARD_WORK_TYPE *work = SHARD_WORK;
    Matrix identity, scale, world, light;
    u64 texture1, texture2;
    IceShard *shard;
    float size;
    AnimatedParticleSlot *particle;
    int i;
    if (work->damageDelay > 0 && --work->damageDelay == 0)
        SET_TIMER(-5, 0);
    BEGIN_SHARDS();
#ifdef FFX_EFFECT_JP
    texture1 = *(u64 *)op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_TEXTURES, 8);
    texture2 = *(u64 *)op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_TEXTURES, 7);
#else
    texture1 = *(u64 *)op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_TEXTURES, 7);
    texture2 = *(u64 *)op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_TEXTURES, 6);
#endif
    sceVu0UnitMatrix(identity);
    world[3][3] = 1.f;
    shard = work->shards;
    for (i = 99; i >= 0; shard++, i--) {
        int color2, color1, alpha;
        struct OmdH *mesh, *pass;
        color1 = shard->color1;
        alpha = 128;
        color2 = shard->color2;
        size = 1.f;
        if (shard->delay > 0)
            --shard->delay;
        else {
            add(shard->angularVelocity, shard->angularVelocity, shard->angularAccel);
            add(shard->angles, shard->angles, shard->angularVelocity);
            shard->angles[0] = wrap(shard->angles[0]);
            shard->angles[1] = wrap(shard->angles[1]);
            shard->angles[2] = wrap(shard->angles[2]);
            add(shard->velocity, shard->velocity, shard->acceleration);
            add(shard->pos, shard->pos, shard->velocity);
            if (shard->hold > 0)
                --shard->hold;
            else {
                if (shard->fadeLeft > 0)
                    --shard->fadeLeft;
                alpha = shard->fadeLeft * 128 / shard->fadeDuration;
                color1 = shard->color1 * shard->fadeLeft / shard->fadeDuration;
                color2 = shard->color2 * shard->fadeLeft / shard->fadeDuration;
            }
            if (shard->scaleLeft > 0)
                --shard->scaleLeft;
            size = sizeOf(shard);
        }
        sceVu0UnitMatrix(scale);
        scale[0][0] = shard->scale[0] * size;
        scale[1][1] = shard->scale[1] * size;
        scale[2][2] = shard->scale[2] * size;
        sceVu0RotMatrixZ(world, scale, shard->angles[2]);
        sceVu0RotMatrixX(world, world, shard->angles[0]);
        sceVu0RotMatrixY(world, world, shard->angles[1]);
        add(world[3], work->focus.f, shard->pos);
        wrap_angle(&shard->lightAngles[0], shard->lightStep[0]);
        wrap_angle(&shard->lightAngles[1], shard->lightStep[1]);
        wrap_angle(&shard->lightAngles[2], shard->lightStep[2]);
        sceVu0RotMatrixZ(light, identity, shard->lightAngles[2]);
        sceVu0RotMatrixX(light, light, shard->lightAngles[0]);
        sceVu0RotMatrixY(light, light, shard->lightAngles[1]);
        switch (shard->material) {
        case 0:
        default:
            mesh = op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_MODELS, 1);
            pass = op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_MODELS, 1);
            break;
        case 1:
            mesh = op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_MODELS, 2);
            pass = op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_MODELS, 3);
            break;
        case 2:
            mesh = op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_MODELS, 4);
            pass = op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_MODELS, 5);
            break;
        }
        wrapUV(&shard->uv[0], shard->uvStep[0], 2.f);
        wrapUV(&shard->uv[1], shard->uvStep[1], 2.f);
        if (alpha > 0)
            DRAW_SHARD(mesh, pass, world, light, texture1, texture2, alpha, color1, color2, shard->tint, shard->uv[0], shard->uv[1]);
    }
    END_SHARDS();
    for (i = 0; i < 2; i++) {
        shard = &work->shards[rand() % 100];
        if (shard->delay > 0 || shard->scaleLeft < 11)
            continue;
        particle = ALLOC_PARTICLE();
        if (!particle)
            continue;
        size = sizeOf(shard);
        INIT_MATERIAL(&particle->animation, *GET_MATERIAL(PARTICLE_MATERIALS, 1));
        add(particle->pos, work->focus.f, shard->pos);
        particle->pos[0] += op_random(5.f);
        particle->pos[1] += op_random(5.f);
        particle->pos[2] += op_random(5.f);
        particle->pos[3] = 1.f;
        particle->velocity[0] = op_random(.5f);
        particle->velocity[1] = op_random(.5f);
        particle->velocity[2] = op_random(.5f);
        particle->angle = op_random(3.1415927f);
        particle->acceleration[0] = particle->velocity[0] * -.01f;
        particle->acceleration[1] = particle->velocity[1] * -.01f;
        particle->acceleration[2] = particle->velocity[2] * -.01f;
        particle->accelerationScale = 1.f;
        particle->baseScale = (op_random(.5f) + 1.f) * .05f * size;
        particle->life = 19;
        particle->colorDuration = 0;
    }
    for (i = 0; i < 2; i++) {
        ShapeAnimation **material;
        shard = &work->shards[rand() % 100];
        if (shard->delay > 0 || shard->scaleLeft < 51)
            continue;
        particle = ALLOC_PARTICLE();
        if (!particle)
            continue;
        material = GET_MATERIAL(PARTICLE_MATERIALS, 0);
        INIT_MATERIAL(&particle->animation, *material);
        add(particle->pos, work->focus.f, shard->pos);
        particle->pos[0] += op_random(5.f);
        particle->pos[1] += op_random(5.f);
        particle->pos[2] += op_random(5.f);
        particle->pos[3] = 1.f;
        particle->velocity[0] = op_random(.01f);
        particle->velocity[1] = -op_random_p(.01f);
        particle->velocity[2] = op_random(.01f);
        particle->angle = op_random(3.1415927f);
        particle->acceleration[0] = 0.f;
        particle->acceleration[1] = 0.f;
        particle->acceleration[2] = 0.f;
        particle->accelerationScale = 1.f;
        particle->baseScale = (op_random(.5f) + 1.f) * .6f;
        particle->zOffset = -100.f;
        particle->life = 32;
        particle->endColor.rgba[3] = 64;
        particle->flags |= 1;
        particle->colorDuration = 0;
    }
}
