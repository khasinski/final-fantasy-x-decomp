#include "common.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 32
#define CHANNEL (AREA + 8)
#define UV ((float (*)[2])0xa10000)
extern unsigned long GS_STATE[];
extern void original(float, int), trial(float, int), run_seeded(void (*)(void), u32);
static unsigned fixture, count, waits, errors, eventCount, trace[1026];

static unsigned bits(float value) {
    union { float f; unsigned u; } result;
    result.f = value;
    return result.u;
}
int hook_func_002DA610(int a, int b) {
    waits++;
    if (a || b) errors++;
    return 0;
}
u32 *hook_func_002DB6D8(int id) {
    if (id != 2) errors++;
    return (u32 *)CHANNEL;
}
void *hook_Sg_GetDBuffDC(int *field) { *field = fixture & 1; return AREA; }
s32 hook_Sg_PacketGetPtr(void) { return (s32)UV; }
void hook_UPDATE_WARP_UV(float *uv, float phase) {
    unsigned i;
    if (uv != UV[0] || phase != (float)fixture) errors++;
    for (i = 0; i < 33 * 33; i++) {
        UV[i][0] = phase + 0.25f * i;
        UV[i][1] = -phase - 0.5f * i;
    }
}
void hook_func_002DBA28(void *channel, int address) {
    unsigned i, words, hash = 0;
    u32 *packet = (u32 *)((u32)address & 0x7fffffff);
    unsigned tag = packet[0] & 0xffff;
    if (channel != CHANNEL || tag > 17) { errors++; return; }
    if (!count) {
        if (tag != 17 || (packet[16] & 0x3fff) != (fixture & 1 ? 0 : 0xd00)) errors++;
    } else if (count <= 1024) {
        unsigned x = (count - 1) / 32, y = (count - 1) % 32;
        if (tag != 13 || (u32)address != (0xf0000000U + (y & 1) * 0x2000)) errors++;
        for (i = 0; i < 4; i++) {
            u32 *v = packet + 8 + 12 * i;
            unsigned col = x + (i & 1), row = y + (i >> 1), idx = row * 33 + col;
            if (v[0] != bits(UV[idx][0]) || v[1] != bits(UV[idx][1]) || v[2] != bits(1.0f)
                || v[4] != 3 * fixture || v[7] != 128 || v[8] != 0x6ff8 + 0x100 * col
                || v[9] != 0x72f8 + 0xd0 * row) errors++;
        }
    } else if (tag != 2) errors++;
    words = (tag + 1) * 4;
    for (i = 0; i < words; i++) hash = (hash << 5) - hash + packet[i];
    if (eventCount < 1026) trace[eventCount++] = hash;
    count++;
}
static void init(unsigned k) {
    unsigned i;
    fixture = k;
    waits = errors = count = eventCount = 0;
    for (i = 0; i < AREA_SIZE; i++) AREA[i] = 0;
    for (i = 0; i < 0x4000 / 4; i++) ((u32 *)0x70000000)[i] = 0x12340000 ^ i ^ k;
    GS_STATE[4] = k + 17;
    GS_STATE[12] = k + 81;
}
static void call_original(void) { original((float)fixture, 3 * fixture); }
static void call_trial(void) { trial((float)fixture, 3 * fixture); }
static int valid(void) { return count == 1026 && waits == 1028 && errors == 0; }
#define original call_original
#define trial call_trial
#include "compare_effect.inc.c"
