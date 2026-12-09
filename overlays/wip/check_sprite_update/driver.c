#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x900
#define ARG ((P6Iter *)AREA)
#if CONTAINER == 9115
typedef SpriteEmitter FixtureEmitter;
#define EMITTER_ORIGIN (STATE->v40)
#else
typedef DirectionalSpriteEmitter FixtureEmitter;
#define EMITTER_ORIGIN (STATE->origin)
#endif
#define STATE ((FixtureEmitter *)(AREA + 0x40))
#define CHILD ((P6Node *)(AREA + 0x140))
#define VTABLE ((P6NodeVt *)(AREA + 0x240))
#define GROUP(g) ((SpriteParticle *)(AREA + 0x300 + 0x100 * (g)))
#define ANIMATION(n) ((SpriteAnimation *)(AREA + 0x600 + (n) * 0x80))
extern float eff_sin_t[4096], WORLD[16], PROJECTION[16];
extern void *PACKET;
extern void original(P6Iter *), trial(P6Iter *), run_seeded(void (*)(void), u32);
static unsigned fixture, rng, eventCount, trace[128], errors, spawns, releases, children, matrices;
static float *matrixOutput;
static unsigned bits(float f) {
    union {
        float f;
        unsigned u;
    } result;
    result.f = f;
    return result.u;
}
static void event(unsigned v) {
    if (eventCount < 128)
        trace[eventCount++] = v;
    else
        errors++;
}
int hook_func_001ACEA0(void) {
    rng = rng * 1664525 + 1013904223;
    return rng >> 16;
}
float hook_func_001ACED8(void) { return (float)(hook_func_001ACEA0() & 31) / 16.0f; }
static void child_update(void *p) {
    if (p != ARG || ARG->cur != CHILD)
        errors++;
    children++;
}
void hook_SPAWN(SpriteSpawnBatch *batch) {
    int g;
    if (batch->ring != &STATE->ring || batch->n < 16 || batch->n > 47)
        errors++;
    for (g = 0; g < 2; g++) {
        batch->out_p[g] = GROUP(g);
        batch->out_n[g] = STATE->ring.n[g];
    }
    event(batch->n);
    spawns++;
}
void hook_RELEASE(FixtureEmitter **p) {
    if (*p != STATE)
        errors++;
    releases++;
}
void hook_func_002DD0B0(float *dst, float *src) {
    int i;
    for (i = 0; i < 4; i++)
        dst[i] = src[i];
}
void hook_func_002DCE08(float *dst, float *m, float *v) {
    int i;
    if (m != PROJECTION)
        errors++;
    for (i = 0; i < 4; i++)
        dst[i] = m[5 * i] * v[i];
}
void hook_func_002DCE38(float *dst, float *m, float *src) {
    int i;
    matrixOutput = dst;
    if (m != WORLD)
        errors++;
    for (i = 0; i < 16; i++)
        dst[i] = m[i] + src[i];
    event(bits(dst[0]));
    event(bits(dst[5]));
    event(bits(dst[13]));
    matrices++;
}
void *hook_func_002CD590(void *frame, SpriteDraw *spr) {
    float *matrix = spr->p10;
    if (matrix != matrixOutput || spr->p1C != matrixOutput ||
        spr->h02 != 128 || spr->b18 || spr->u08)
        errors++;
    event((u32)frame);
    event(spr->color);
    event((u32)spr->packet);
    event(bits(matrix[0]));
    return (u8 *)spr->packet + 17;
}
static void init(unsigned k) {
    unsigned i, g, n;
    P6Node *root = (P6Node *)STATE;
    fixture = k;
    rng = k + 32;
    matrixOutput = 0;
    errors = spawns = releases = children = matrices = eventCount = 0;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = 0;
    for (i = 0; i < 4096; i++)
        eff_sin_t[i] = ((int)(i & 31) - 15) * 0.03125f;
    for (i = 0; i < 16; i++)
        PROJECTION[i] = WORLD[i] = (i % 5 == 0);
    PACKET = (void *)(0x100 + k);
    ARG->cur = root;
    ARG->mark = 1;
    root->mark = (k % 7 == 0);
    root->last = k & 1 ? CHILD : root;
    CHILD->prev = root;
    CHILD->vt = VTABLE;
    VTABLE->fn[7] = child_update;
    STATE->age = k % 3 ? 0.0f : 1.0f;
    STATE->live = k & 2 ? 0 : 1;
#if CONTAINER == 9115
    STATE->cooldown = k % 4;
#else
    for (i = 0; i < 4; i++)
        STATE->velocity[i] = (float)(k + i) * 0.125f;
#endif
    for (i = 0; i < 4; i++)
        EMITTER_ORIGIN[i] = (float)(k + i);
    for (g = 0; g < 2; g++) {
        SpriteAnimation *a = ANIMATION(g);
        a->count = 2;
        a->frames[0].off = 0x40;
        a->frames[0].dur = 0x180;
        a->frames[1].off = 0x50;
        a->frames[1].dur = 0x200;
        STATE->anims[g] = a;
        STATE->ring.p[g] = GROUP(g);
        STATE->ring.n[g] = (k + g) % 4;
        for (n = 0; n < STATE->ring.n[g]; n++) {
            SpriteParticle *p = &GROUP(g)[n];
            p->active = (k + n) & 1;
            p->animationIndex = n & 1;
            p->c.color = (k & 8) ? 0x00808080 : 0x80808080;
            p->anim.frame = (k + n) % 3;
            p->anim.timer = k * 3;
            p->rot = k * 431;
            p->baseScale = 0.25f;
            p->growth = (k & 4) ? 3.9f : 0.5f;
            p->vx = 1.0f;
            p->vy = -1.0f;
            p->vz = 0.5f;
            p->pos[0] = k;
            p->pos[1] = n;
            p->pos[2] = g;
            p->pos[3] = 1;
        }
    }
}
static int valid(void) {
    int updated = fixture % 7 != 0;
    int released = updated && fixture % 3 == 0 && (fixture & 2);
    int spawned = updated && fixture % 3 != 0;
#if CONTAINER == 9115
    spawned = spawned && fixture % 4 == 0;
#endif
    if (errors || releases != (unsigned)released || spawns != (unsigned)spawned ||
        children != (unsigned)(updated && (fixture & 1)))
        return 0;
    if (updated && !released && (unsigned)STATE->live != matrices)
        return 0;
    return 1;
}
static void retail_call(void) {
    original(ARG);
    event((u32)PACKET);
    event(rng);
}
static void trial_call(void) {
    trial(ARG);
    event((u32)PACKET);
    event(rng);
}
#define original retail_call
#define trial trial_call
#include "compare_effect.inc.c"
