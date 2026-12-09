#include "trail_types.h"
#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x1800
extern void trial(Task *), original(Task *), run_seeded(void (*)(void), u32);
static u32 trace[8192], eventCount, overflow, drawCount, scenario;
static void note(u32 x) {
    if (eventCount < sizeof(trace) / sizeof(trace[0]))
        trace[eventCount++] = x;
    else
        overflow = 1;
}
static void scalar(float x) {
    union {
        float f;
        u32 u;
    } t;
    t.f = x;
    note(t.u);
}
static void visit(Visit *v) {
    note(15);
    note((u8 *)v->source - AREA);
    note(v->mark);
}
static Methods methods = {{0}, visit};
void hook_func_002DD0B0(float *dst, float *src) {
    int i;
    note(1);
    for (i = 0; i < 4; i++) {
        dst[i] = src[i];
        scalar(dst[i]);
    }
}
void hook_func_002DD0C0(float *dst, float *src) {
    int i;
    note(2);
    for (i = 0; i < 16; i++)
        dst[i] = src[i];
}
void hook_func_002DD038(float *dst, float *a, float *b) {
    int i;
    note(3);
    for (i = 0; i < 4; i++) {
        dst[i] = a[i] - b[i];
        scalar(dst[i]);
    }
}
void hook_func_002DCFB8(float *dst, float *a, float d) {
    int i;
    note(4);
    scalar(d);
    for (i = 0; i < 4; i++)
        dst[i] = a[i] / d;
}
void hook_func_002DD128(float *dst) {
    int i;
    note(5);
    for (i = 0; i < 16; i++)
        dst[i] = (i % 5 == 0);
}
float hook_PATH_LENGTH(float *v) {
    float x = VU0_KE_LENGTH_XYZ(v);
    note(6);
    scalar(x);
    return x;
}
void *hook_func_002CD590(void *image, Draw *d) {
    int i;
    note(7);
    note((u8 *)image - AREA);
    note(d->intensity);
    note(*(u32 *)d->color);
    note((u32)d->packet);
    for (i = 0; i < 16; i++)
        scalar(((float *)d->matrix)[i]);
    if (++drawCount == 1 && (scenario & 1)) {
        Trail *trail = ((Task *)AREA)->trail;
        trail->ticks += 461;
        trail->animation->count = 1;
        trail->animation->frames[0].duration += 3;
    }
    return (u8 *)d->packet + 0x20;
}
#define RELEASE_CALL(name, code)                                                                             \
    void hook_##name(void **entry) {                                                                         \
        note(code);                                                                                          \
        note((u8 *)*entry - AREA);                                                                           \
    }
RELEASE_CALL(func_01B0B8F8, 20)
RELEASE_CALL(func_01B0B800, 21)
RELEASE_CALL(func_01B0BD78, 22)
RELEASE_CALL(func_01B0BCD0, 23)
RELEASE_CALL(func_01B0CA30, 24)
RELEASE_CALL(func_01B0C988, 25)
RELEASE_CALL(func_01B10968, 26)
RELEASE_CALL(func_01B10940, 27)
static void init(unsigned k) {
    int i, j;
    Task *task = (Task *)AREA;
    Trail *trail = (Trail *)(AREA + 0x100);
    u8 *shape = AREA + 0x1000;
    scenario = k;
    eventCount = overflow = drawCount = 0;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = 0;
    D_01B00048 = (void *)0x81300;
    D_01B008E4 = k;
    for (i = 0; i < 4096; i++)
        SIN_TABLE[i] = (int)(i % 31 - 15) / 16.0f;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            D_01B00760[i][j] = (i == j);
            D_01B00810[i][j] = (i == j);
            D_01B00850[i][j] = (i == j);
        }
    task->trail = trail;
    task->handle = AREA + 0x90;
    trail->state = (k % 8 < 2) ? 0 : ((k % 8 < 6) ? 1 : ((k & 1) ? 0x2000 : 0x1000));
    trail->timer = (int)(k % 5) - 2;
    trail->samples = (k * 7) % 27;
    trail->opacity = k % 4 == 0 ? 0.035f : 0.66f;
    trail->ticks = k * 917u;
    trail->source = (TrailSource *)(AREA + 0x800);
    trail->source->methods = &methods;
    trail->animation = (Animation *)shape;
    *(s16 *)(shape + 6) = 3;
    *(s16 *)(shape + 18) = 2 + k % 3;
    for (i = 0; i < 3; i++)
        *(s16 *)(shape + 16 + i * 8) = 64 + i * 16;
    for (i = 0; i < 16; i++)
        for (j = 0; j < 4; j++)
            trail->history[i][j] = j == 3 ? 1.0f : ((i * (j + 1) + k % 7) % 13) * (k % 9 == 0 ? 0 : 0.25f);
    for (j = 0; j < 4; j++)
        trail->source->position[j] = (j == 3) ? 1.0f : k * .125f + j * .25f;
}
static int valid(void) {
    return !overflow && eventCount >= 3;
}
static void invoke_trial(void) {
    trial((Task *)AREA);
}
static void invoke_original(void) {
    original((Task *)AREA);
}
#define trial invoke_trial
#define original invoke_original
#include "compare_effect.inc.c"
