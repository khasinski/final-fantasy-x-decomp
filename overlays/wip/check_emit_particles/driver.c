#include "particle_emit_types.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x4000

extern u8 *EFFECT;
extern int OBJECTS[];
extern void trial(void), original(void), MODEL_UPDATE(void);
extern void run_seeded(void (*procedure)(void), u32 seed);
static u32 trace[2048], eventCount, rng, transformed, objectCalls, fixture;

static void note(u32 x) { trace[eventCount++] = x; }
static void scalar(float x) {
    union {
        float f;
        u32 u;
    } v;
    v.f = x;
    note(v.u);
}
void hook_func_002DD128(float *m) {
    int i;
    note(1);
    for (i = 0; i < 16; i++)
        m[i] = (i % 5 == 0);
}
void hook_func_002DD270(float *dst, float *src, float angle) {
    int i;
    note(2);
    scalar(angle);
    for (i = 0; i < 16; i++)
        dst[i] = src[i];
    dst[4] += angle;
}
void hook_func_002DCE38(float *dst, float *a, float *b) {
    int i;
    note(3);
    for (i = 0; i < 16; i++)
        dst[i] = a[i] + b[i];
}
void hook_func_002DCE08(float *dst, float *m, float *src) {
    int i;
    note(4);
    note((u8 *)src - AREA);
    transformed++;
    for (i = 0; i < 4; i++)
        dst[i] = src[0] * m[i] + src[1] * m[i + 4] + src[2] * m[i + 8] + src[3] * m[i + 12];
}
void hook_func_002DD998(float *dst, float *src, float scale) {
    int i;
    note(5);
    scalar(scale);
    for (i = 0; i < 4; i++)
        dst[i] = src[i] * scale;
}
float hook_func_002B3DB0(float x) {
    note(6);
    scalar(x);
    rng = rng * 1664525u + 1013904223u;
    return x * ((rng >> 16) & 63) / 64.0f;
}
void hook_INIT_MODEL(void *res, u8 *model, int id, int a, int b, int c, float scale) {
    note(7);
    note((u32)res);
    note(model - AREA);
    note(id);
    note(a);
    note(b);
    note(c);
    scalar(scale);
    model[0] = 0x51;
}
void hook_INIT_COLOR(ColorTrack *track, int frames) {
    note(8);
    note((u8 *)track - AREA);
    note(track->flags);
    note(track->opacity);
    note(frames);
    track->pad00[0] = frames;
}
void hook_SET_OBJECT(int id, int kind) {
    note(9);
    note(id);
    note(kind);
    objectCalls++;
}
void hook_INIT_BURST(Burst *burst, int frames) {
    note(10);
    note((u8 *)burst - AREA);
    note(frames);
    burst->pad00[0] = frames;
}

static int countdown(unsigned k) {
    static int values[] = {1, 0, -1, 2, 1, 5, 1, 1};
    return values[k % 8];
}
static void init(unsigned k) {
    Emitter *emitter = (Emitter *)(AREA + EMITTER_OFFSET);
    int i, j;
    EFFECT = AREA;
    fixture = k;
    transformed = objectCalls = eventCount = 0;
    rng = k + 5;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = (u8)(i + k);
    OBJECTS[1] = (int)(k % 14) - 2;
    emitter->countdown = countdown(k);
    for (i = 0; i < 4; i++) {
        emitter->velocity[i] = (int)k - i;
        emitter->acceleration[i] = i * 0.25f;
        emitter->position[i] = 2 * i;
        for (j = 0; j < 4; j++)
            emitter->matrix[i][j] = (i == j ? 1.0f : 0.125f);
        for (j = 0; j < 18; j++)
            emitter->particles[j].offset[i] = j - i + (int)k / 8.0f;
    }
}
static int valid(void) {
    Emitter *emitter = (Emitter *)(AREA + EMITTER_OFFSET);
    int active = countdown(fixture) == 1;
    if (emitter->countdown != countdown(fixture) - 1 || transformed != (active ? 18 : 0) ||
        objectCalls != (active && OBJECTS[1] > 0 ? OBJECTS[1] : 0) || eventCount >= 2048)
        return 0;
    if (active && (emitter->phase != 2 || AREA[MODEL_OFFSET + 0x126] != 2 ||
                   *(void (**)(void))(AREA + MODEL_OFFSET + 0x104) != MODEL_UPDATE ||
                   AREA[BURST_OFFSET] != 40))
        return 0;
    return 1;
}
#include "compare_effect.inc.c"
