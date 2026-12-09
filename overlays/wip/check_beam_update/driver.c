#include "common.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0xb00
#define ANIM (AREA + 0xa80)
#define SEG(i) (AREA + 0x70 + 0x270 * (i))
#define WORD(p, n) (*(int *)((p) + (n)))
#define HALF(p, n) (*(s16 *)((p) + (n)))
#define FLOAT(p, n) (*(float *)((p) + (n)))
extern u8 *STORAGE_01B05B58, STORAGE_01B007A0[], STORAGE_01B05B60[];
extern void original(void *), trial(void *), run_seeded(void (*)(void), u32);
static unsigned fixture, draws, trails, released, finalized, errors, eventCount, trace[64];
static void event(u32 v) {
    if (eventCount < 64)
        trace[eventCount++] = v;
    else
        errors++;
}
static u32 bits(float f) {
    union {
        float f;
        u32 u;
    } v;
    v.f = f;
    return v.u;
}
void hook_func_002DD968(float *o, float *s, float *e, float t) {
    int i;
    for (i = 0; i < 4; i++)
        o[i] = s[i] + (e[i] - s[i]) * t;
}
void hook_func_002DD128(float *m) {
    int i;
    for (i = 0; i < 16; i++)
        m[i] = (i % 5 == 0);
}
float hook_func_01B04BF0(float a, float b, float c, float t) { return a + b * t - c; }
float hook_func_01B04C80(float a, float b, float c, float d, float e, float t) {
    return a + b * t + c - d * t + e;
}
void hook_func_01B04E38(float *d, float *a, float *b) {
    int i;
    for (i = 0; i < 4; i++)
        d[i] = a[i] - b[i];
}
void hook_func_01B05060(float *m, float *d) {
    m[0] = d[0];
    m[5] = d[1];
}
void hook_func_01B02EB8(float *v, float *p) {
    hook_func_002DD128(v);
    hook_func_002DD128(p);
}
void hook_func_002DD1C8(float *d, float *m, float a) { d[0] = m[0] + a; }
void hook_func_002DCE38(float *d, float *a, float *b) {
    int i;
    for (i = 0; i < 16; i++)
        d[i] = a[i] + b[i];
}
void hook_func_002DCE08(float *d, float *m, float *p) {
    int i;
    for (i = 0; i < 4; i++)
        d[i] = m[5 * i] * p[i];
}
void hook_func_002DD998(float *d, float *a, float k) {
    int i;
    for (i = 0; i < 4; i++)
        d[i] = a[i] * k;
}
void *hook_func_002CD590(u8 *packet, u8 *draw) {
    float *m = *(float **)(draw + 16);
    if (draw != STORAGE_01B007A0 || draws >= 4)
        errors++;
    event((u32)(packet - ANIM));
    event(WORD(draw, 4));
    event(bits(m[0]));
    event(bits(m[13]));
    draws++;
    return packet;
}
void hook_func_01B05730(u8 *dst, float *m, float *p) {
    if (trails >= 4 || dst != SEG(trails) + 0x30 || p != (float *)(SEG(trails) + 16))
        errors++;
    event(bits(m[0]));
    event(bits(p[1]));
    trails++;
}
void hook_func_01B03A88(void *p, float *v) {
    if (p != STORAGE_01B05B60)
        errors++;
    event(bits(v[0]));
}
int hook_func_01B038E8(void *p) {
    if (p != STORAGE_01B05B60)
        errors++;
    finalized++;
    return fixture & 1;
}
void hook_func_01B03E28(void *p) {
    if (p != AREA + 0xad0)
        errors++;
    released++;
}
static void init(unsigned k) {
    int i, j;
    fixture = k;
    errors = draws = trails = released = finalized = eventCount = 0;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = 0;
    for (i = 0; i < 32; i++)
        STORAGE_01B007A0[i] = 0;
    STORAGE_01B05B58 = AREA;
    hook_func_002DD128((float *)AREA);
    for (i = 0; i < 12; i++)
        ((float *)(AREA + 64))[i] = k + i * 0.25f;
    WORD(AREA, 0xa38) = k % 6;
    HALF(ANIM, 6) = 3;
    for (i = 0; i < 3; i++) {
        HALF(ANIM, 16 + 8 * i) = 0x20 + i;
        HALF(ANIM, 18 + 8 * i) = 800 + i;
        ANIM[20 + 8 * i] = k & 1 ? 128 : 0;
    }
    for (i = 0; i < 4; i++) {
        u8 *s = SEG(i);
        *(u8 **)s = ANIM;
        WORD(s, 4) = (k + i) % 3 != 0;
        HALF(s, 8) = (k + i) % 3;
        HALF(s, 10) = ((k + i) & 1) ? 511 : 700;
        for (j = 0; j < 4; j++)
            FLOAT(s, 16 + 4 * j) = i + j;
        WORD(s, 32) = k * 19 + i;
        FLOAT(s, 36) = 0.5f + i;
        WORD(s, 0x258) = k & 2 ? 0 : 7 + i;
        FLOAT(s, 0x260) = ((int)((k + i) % 3) - 1) * 3.5f;
    }
}
static void retail_call(void) { original(AREA + 0xad0); }
static void trial_call(void) { trial(AREA + 0xad0); }
static int valid(void) {
    unsigned active = fixture % 6 > 1, fading = !active && !(fixture & 2);
    return !errors && draws == 4 * active && finalized == active &&
           released == (!active && !fading) && trails == 4 * (active || fading);
}
#define original retail_call
#define trial trial_call
#include "compare_effect.inc.c"
