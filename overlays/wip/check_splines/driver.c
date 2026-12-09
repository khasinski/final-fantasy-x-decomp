#include "common.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x5400
#define STRIDE (RENDER_OFFSET + 0x240)

extern u8 *WORK, RESOURCES[];
extern void trial(void), original(void), UPDATE_SPLINES(void);
extern void run_seeded(void (*procedure)(void), u32 stackSeed);
static unsigned rng, eventCount, renderCount;
static int resourceId;
static u32 trace[2048];
static u8 task[16];

static void note(u32 value) { trace[eventCount++] = value; }
static void scalar(float x) {
    union {
        float f;
        u32 u;
    } v;
    v.f = x;
    note(v.u);
}
static void vector(const float *v) {
    int i;
    for (i = 0; i < 4; i++)
        scalar(v[i]);
}
static unsigned next(void) {
    rng = rng * 1664525u + 1013904223u;
    return rng >> 8;
}

int hook_func_002EFD78(void) {
    note(1);
    return next() & 0x7fff;
}
float hook_func_002B3DB0(float x) {
    note(2);
    scalar(x);
    return x * (next() & 31) / 32.0f;
}
float hook_func_002B3DF8(float x) {
    note(3);
    scalar(x);
    return x * ((int)(next() & 63) - 32) / 32.0f;
}
void hook_func_002DD128(float *m) {
    int i;
    note(4);
    for (i = 0; i < 16; i++)
        m[i] = i % 5 == 0 ? 1.0f : 0.0f;
}
static void rotate(float *out, float *in, float angle, int axis) {
    int i;
    note(axis);
    scalar(angle);
    for (i = 0; i < 16; i++)
        out[i] = in[i];
    out[axis] += angle / 4.0f;
}
void hook_func_002DD318(float *out, float *in, float angle) { rotate(out, in, angle, 5); }
void hook_func_002DD1C8(float *out, float *in, float angle) { rotate(out, in, angle, 6); }
void hook_func_002DD270(float *out, float *in, float angle) { rotate(out, in, angle, 7); }
void hook_func_002DCE38(float *out, float *a, float *b) {
    float tmp[16];
    int i;
    note(8);
    for (i = 0; i < 16; i++)
        tmp[i] = a[i] + b[i];
    for (i = 0; i < 16; i++)
        out[i] = tmp[i];
}
void hook_func_002DCE08(float *out, float *m, float *v) {
    int i;
    note(9);
    vector(v);
    for (i = 0; i < 4; i++)
        out[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i] * v[3];
}
void hook_GET_ANGLES(float *angles, float *start, float *end) {
    int i;
    note(10);
    vector(start);
    vector(end);
    for (i = 0; i < 4; i++)
        angles[i] = (end[i] - start[i]) / 16.0f;
}
int *hook_GET_RESOURCE(void *address, int id) {
    note(11);
    note((u32)address);
    note(id);
    return &resourceId;
}
void hook_INIT_RENDER(u8 *out, int resource, float *start) {
    note(12);
    note(out - AREA);
    note(resource);
    vector(start);
    out[0] = ++renderCount;
    out[1] = resource;
}
void *hook_CREATE_UPDATE(void (*callback)(void)) {
    note(13);
    note((u32)callback);
    return task;
}
void hook_QUEUE_UPDATE(u8 *queued) {
    note(14);
    note(queued == task);
}
void hook_INIT_TRACK(float *p, int a, int b, float x, float y) {
    note(15);
    note((u8 *)p - AREA);
    note(a);
    note(b);
    scalar(x);
    scalar(y);
    p[0] = a;
    p[1] = b;
    p[2] = x;
    p[3] = y;
}
static void init(unsigned k) {
    int i;
    WORK = AREA;
    resourceId = 1 + k;
    rng = k * 753043u;
    eventCount = renderCount = 0;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = 0x5a ^ (k + i);
    for (i = 0; i < 4; i++) {
        ((float *)(AREA + 0xf60))[i] = (int)(k % 17) - i;
        ((float *)(AREA + 0xfc0))[i] = (int)(k % 9) + 2 * i;
    }
    *(float *)(AREA + 0xfb4) = ((int)k - 64) / 8.0f;
}
static int valid(void) {
    int j;
    if (renderCount != 16 || eventCount >= 2048 || ((float *)(AREA + TRACK_OFFSET))[4] != 0.6f)
        return 0;
    for (j = 0; j < 16; j++) {
        u8 *p = AREA + SPLINE_ARRAY + STRIDE * j;
        int *fields = (int *)(p + RENDER_OFFSET + 0x228);
        if (p[RENDER_OFFSET] != j + 1 || fields[0] != 50 || fields[2] < 20 || fields[2] > 25 ||
            fields[2] != fields[3] || p[RENDER_OFFSET + 0x210] != 32 ||
            p[RENDER_OFFSET + 0x214] != 64)
            return 0;
    }
    return 1;
}
#include "compare_effect.inc.c"
