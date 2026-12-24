/* The includer defines SHARD_WORK_TYPE, a type with focus, shards and damageDelay, or only SHARD_COUNTDOWN_OFFSET. */
#include "animated_particle_slot.h"
#include "ice_shard.h"
#include "ffx/types.h"
#include "vu0.h"
#include "ffx/oef2.h"
#ifndef SHARD_WORK_TYPE
#include "p8_types.h"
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
static inline void add(float *d, const float *a, const float *b)
{
    VU0_ADD_XYZ(d, a, b);
}
static inline float wrap(float f)
{
    if (f > 3.1415927f)
        f -= 6.2831855f;
    else if (f < -3.1415927f)
        f += 6.2831855f;
    return f;
}
/* Wraps in place rather than through wrap(): the extra inline return copy would grow the
 * pre-GCSE insn count, and with it the expression hash table, which reorders the spill
 * slots of the loop's hoisted addresses. */
static inline void wrapStep(float *a, float d)
{
    float f = *a + d;
    if (f > 3.1415927f)
        f -= 6.2831855f;
    else if (f < -3.1415927f)
        f += 6.2831855f;
    *a = f;
}
static inline void wrapUV(float *a, float d, float hi)
{
    *a += d;
    if (*a > hi)
        *a -= 1.f;
    else if (*a < 1.f)
        *a += 1.f;
}
static inline float lerp(float a, float b, float t)
{
    return (1.f - t) * a + t * b;
}
static inline float strength(IceShard *s)
{
    return lerp(.5f, 1.f, (float)s->scaleLeft / (float)s->scaleDuration);
}
void UPDATE_SHARDS(void)
{
    SHARD_WORK_TYPE *w = SHARD_WORK;
    Matrix identity, scale, world, light;
    u64 tag0, tag1;
    IceShard *s;
    float k;
    AnimatedParticleSlot *p;
    int i;
    if (w->damageDelay > 0 && --w->damageDelay == 0)
        SET_TIMER(-5, 0);
    BEGIN_SHARDS();
    tag0 = *(u64 *)op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_TEXTURES, 7);
    tag1 = *(u64 *)op_oef2_a_get(&SHARD_RESOURCES, OEF2_TABLE_TEXTURES, 6);
    sceVu0UnitMatrix(identity);
    world[3][3] = 1.f;
    s = w->shards;
    for (i = 99; i >= 0; s++, i--) {
        int c2, c1, alpha;
        struct OmdH *mesh, *pass;
        c1 = s->color1;
        alpha = 128;
        c2 = s->color2;
        k = 1.f;
        if (s->delay > 0)
            --s->delay;
        else {
            add(s->angularVelocity, s->angularVelocity, s->angularAccel);
            add(s->angles, s->angles, s->angularVelocity);
            s->angles[0] = wrap(s->angles[0]);
            s->angles[1] = wrap(s->angles[1]);
            s->angles[2] = wrap(s->angles[2]);
            add(s->velocity, s->velocity, s->acceleration);
            add(s->pos, s->pos, s->velocity);
            if (s->hold > 0)
                --s->hold;
            else {
                if (s->fadeLeft > 0)
                    --s->fadeLeft;
                alpha = s->fadeLeft * 128 / s->fadeDuration;
                c1 = s->color1 * s->fadeLeft / s->fadeDuration;
                c2 = s->color2 * s->fadeLeft / s->fadeDuration;
            }
            if (s->scaleLeft > 0)
                --s->scaleLeft;
            k = strength(s);
        }
        sceVu0UnitMatrix(scale);
        scale[0][0] = s->scale[0] * k;
        scale[1][1] = s->scale[1] * k;
        scale[2][2] = s->scale[2] * k;
        sceVu0RotMatrixZ(world, scale, s->angles[2]);
        sceVu0RotMatrixX(world, world, s->angles[0]);
        sceVu0RotMatrixY(world, world, s->angles[1]);
        add(world[3], w->focus.f, s->pos);
        wrapStep(&s->lightAngles[0], s->lightStep[0]);
        wrapStep(&s->lightAngles[1], s->lightStep[1]);
        wrapStep(&s->lightAngles[2], s->lightStep[2]);
        sceVu0RotMatrixZ(light, identity, s->lightAngles[2]);
        sceVu0RotMatrixX(light, light, s->lightAngles[0]);
        sceVu0RotMatrixY(light, light, s->lightAngles[1]);
        switch (s->material) {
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
        wrapUV(&s->uv[0], s->uvStep[0], 2.f);
        wrapUV(&s->uv[1], s->uvStep[1], 2.f);
        if (alpha > 0)
            DRAW_SHARD(mesh, pass, world, light, tag0, tag1, alpha, c1, c2, s->tint, s->uv[0], s->uv[1]);
    }
    END_SHARDS();
    for (i = 0; i < 2; i++) {
        s = &w->shards[rand() % 100];
        if (s->delay > 0 || s->scaleLeft < 11)
            continue;
        p = ALLOC_PARTICLE();
        if (!p)
            continue;
        k = strength(s);
        INIT_MATERIAL(&p->animation, *GET_MATERIAL(PARTICLE_MATERIALS, 1));
        add(p->pos, w->focus.f, s->pos);
        p->pos[0] += op_random(5.f);
        p->pos[1] += op_random(5.f);
        p->pos[2] += op_random(5.f);
        p->pos[3] = 1.f;
        p->velocity[0] = op_random(.5f);
        p->velocity[1] = op_random(.5f);
        p->velocity[2] = op_random(.5f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = p->velocity[0] * -.01f;
        p->acceleration[1] = p->velocity[1] * -.01f;
        p->acceleration[2] = p->velocity[2] * -.01f;
        p->accelerationScale = 1.f;
        p->baseScale = (op_random(.5f) + 1.f) * .05f * k;
        p->life = 19;
        p->colorDuration = 0;
    }
    for (i = 0; i < 2; i++) {
        ShapeAnimation **m;
        s = &w->shards[rand() % 100];
        if (s->delay > 0 || s->scaleLeft < 51)
            continue;
        p = ALLOC_PARTICLE();
        if (!p)
            continue;
        m = GET_MATERIAL(PARTICLE_MATERIALS, 0);
        INIT_MATERIAL(&p->animation, *m);
        add(p->pos, w->focus.f, s->pos);
        p->pos[0] += op_random(5.f);
        p->pos[1] += op_random(5.f);
        p->pos[2] += op_random(5.f);
        p->pos[3] = 1.f;
        p->velocity[0] = op_random(.01f);
        p->velocity[1] = -op_random_p(.01f);
        p->velocity[2] = op_random(.01f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.f;
        p->acceleration[1] = 0.f;
        p->acceleration[2] = 0.f;
        p->accelerationScale = 1.f;
        p->baseScale = (op_random(.5f) + 1.f) * .6f;
        p->zOffset = -100.f;
        p->life = 32;
        p->endColor.rgba[3] = 64;
        p->flags |= 1;
        p->colorDuration = 0;
    }
}
