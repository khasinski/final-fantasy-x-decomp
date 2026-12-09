#include "common.h"
#include "ffx/types.h"
#include "vu0.h"
/* Each record drives two transforms, a pair of mesh materials, and two independent UV phases. */
typedef struct {
    float pos[4], angles[4], velocity[4], acceleration[4], angularVelocity[4], angularAccel[4];
    float lightAngles[4], lightStep[4], scale[4];
    float uv[2], uvStep[2];
    s32 fadeDuration, fadeLeft, hold, delay, scaleDuration, scaleLeft, color1, color2, material, drawFlags;
    u8 pad[8];
} Shard;
typedef struct {
    u8 data[0x9f0];
    float origin[4];
    Shard shards[100];
    u8 rest[SHARD_COUNTDOWN_OFFSET - 0x5b40];
    int countdown;
} Work;
typedef struct {
    float pos[4], velocity[4], accel[4];
    u8 material[12];
    float size;
    u8 pad[4];
    float zOffset;
    u8 p48[4];
    int duration, age;
    u8 end[0x17];
    u8 alpha;
    u8 p6c[4];
    u16 flags;
} ShardParticle;
typedef float Matrix[4][4];
extern Work *SHARD_WORK;
extern u8 SHARD_RESOURCES[], PARTICLE_MATERIALS[];
extern void SET_TIMER(int, int), BEGIN_SHARDS(void), END_SHARDS(void);
extern void *func_002B49A0(void *, int, int);
extern void func_002DD128(Matrix), func_002DD1C8(Matrix, Matrix, float), func_002DD270(Matrix, Matrix, float),
    func_002DD318(Matrix, Matrix, float);
struct OmdH;
extern void DRAW_SHARD(struct OmdH *, struct OmdH *, Matrix, Matrix, u64, u64, int, int, int, int, float, float);
extern int func_002EFD78(void);
extern float func_002B3DB0(float), func_002B3DF8(float);
extern ShardParticle *ALLOC_PARTICLE(void);
extern void **GET_MATERIAL(void *, int);
extern void INIT_MATERIAL(void *, void *);
static inline void add(float *d, const float *a, const float *b)
{
    VU0_LQC2(1, 0, a);
    VU0_LQC2(2, 0, b);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, d);
}
static inline float wrap(float f)
{
    if (f > 3.1415927f)
        return f - 6.2831855f;
    if (f < -3.1415927f)
        return f + 6.2831855f;
    return f;
}
static inline float wrapUV(float f)
{
    if (f > 2.f)
        return f - 1.f;
    if (f < 1.f)
        return f + 1.f;
    return f;
}
static inline float strength(Shard *s)
{
    float r = (float)s->scaleLeft / (float)s->scaleDuration;
    return (1.f - r) * .5f + r;
}
static inline void emit(Work *w, int kind)
{
    int i;
    Shard *s = &w->shards[func_002EFD78() % 100];
    ShardParticle *p;
    float k;
    if (s->delay > 0 || s->scaleLeft < (kind ? 11 : 51))
        return;
    p = ALLOC_PARTICLE();
    if (!p)
        return;
    if (kind)
        k = strength(s);
    INIT_MATERIAL(p->material, *GET_MATERIAL(PARTICLE_MATERIALS, kind));
    add(p->pos, w->origin, s->pos);
    for (i = 0; i < 3; i++)
        p->pos[i] += func_002B3DB0(5.f);
    p->pos[3] = 1.f;
    if (kind) {
        for (i = 0; i < 3; i++)
            p->velocity[i] = func_002B3DB0(.5f);
        p->velocity[3] = func_002B3DB0(3.1415927f);
        for (i = 0; i < 3; i++)
            p->accel[i] = p->velocity[i] * -.01f;
        p->accel[3] = 1.f;
        p->size = (func_002B3DB0(.5f) + 1.f) * .05f * k;
        p->duration = 19;
    } else {
        p->velocity[0] = func_002B3DB0(.01f);
        p->velocity[1] = -func_002B3DF8(.01f);
        p->velocity[2] = func_002B3DB0(.01f);
        p->velocity[3] = func_002B3DB0(3.1415927f);
        p->accel[0] = p->accel[1] = p->accel[2] = 0.f;
        p->accel[3] = 1.f;
        p->size = (func_002B3DB0(.5f) + 1.f) * .6f;
        p->zOffset = -100.f;
        p->duration = 32;
        p->alpha = 64;
        p->flags |= 1;
    }
    p->age = 0;
}
void UPDATE_SHARDS(void)
{
    Work *w = SHARD_WORK;
    Matrix identity, scale, world, light;
    u64 tag0, tag1;
    int i, j;
    if (w->countdown > 0 && --w->countdown == 0)
        SET_TIMER(-5, 0);
    BEGIN_SHARDS();
    tag0 = *(u64 *)func_002B49A0(SHARD_RESOURCES, 2, 7);
    tag1 = *(u64 *)func_002B49A0(SHARD_RESOURCES, 2, 6);
    func_002DD128(identity);
    for (i = 0; i < 100; i++) {
        Shard *s = &w->shards[i];
        int alpha = 128, c1 = s->color1, c2 = s->color2;
        float k = 1.f;
        struct OmdH *mesh, *pass;
        if (s->delay > 0)
            --s->delay;
        else {
            add(s->angularVelocity, s->angularVelocity, s->angularAccel);
            add(s->angles, s->angles, s->angularVelocity);
            for (j = 0; j < 3; j++)
                s->angles[j] = wrap(s->angles[j]);
            add(s->velocity, s->velocity, s->acceleration);
            add(s->pos, s->pos, s->velocity);
            if (s->hold > 0)
                --s->hold;
            else {
                if (s->fadeLeft > 0)
                    --s->fadeLeft;
                alpha = (s32)((u32)s->fadeLeft * 128) / s->fadeDuration;
                c1 = (s32)((u32)c1 * s->fadeLeft) / s->fadeDuration;
                c2 = (s32)((u32)c2 * s->fadeLeft) / s->fadeDuration;
            }
            if (s->scaleLeft > 0)
                --s->scaleLeft;
            k = strength(s);
        }
        func_002DD128(scale);
        for (j = 0; j < 3; j++)
            scale[j][j] = s->scale[j] * k;
        func_002DD1C8(world, scale, s->angles[2]);
        func_002DD270(world, world, s->angles[0]);
        func_002DD318(world, world, s->angles[1]);
        add(world[3], w->origin, s->pos);
        for (j = 0; j < 3; j++)
            s->lightAngles[j] = wrap(s->lightAngles[j] + s->lightStep[j]);
        func_002DD1C8(light, identity, s->lightAngles[2]);
        func_002DD270(light, light, s->lightAngles[0]);
        func_002DD318(light, light, s->lightAngles[1]);
        switch (s->material) {
        case 1:
            mesh = func_002B49A0(SHARD_RESOURCES, 4, 2);
            pass = func_002B49A0(SHARD_RESOURCES, 4, 3);
            break;
        case 2:
            mesh = func_002B49A0(SHARD_RESOURCES, 4, 4);
            pass = func_002B49A0(SHARD_RESOURCES, 4, 5);
            break;
        default:
            mesh = func_002B49A0(SHARD_RESOURCES, 4, 1);
            pass = func_002B49A0(SHARD_RESOURCES, 4, 1);
            break;
        }
        for (j = 0; j < 2; j++)
            s->uv[j] = wrapUV(s->uv[j] + s->uvStep[j]);
        if (alpha > 0)
            DRAW_SHARD(mesh, pass, world, light, tag0, tag1, alpha, c1, c2, s->drawFlags, s->uv[0], s->uv[1]);
    }
    END_SHARDS();
    for (i = 0; i < 2; i++)
        emit(w, 1);
    for (i = 0; i < 2; i++)
        emit(w, 0);
}
