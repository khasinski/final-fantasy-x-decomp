#include "p6_overlay.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x1900
#define ARGS (AREA + 0x1800)
#define IDS (AREA + 0x1820)
#define PARENT ((P6Node *)(AREA + 0x1840))

extern void original(void *), trial(void *), run_seeded(void (*)(void), u32);
static unsigned eventCount, trace[2048], fixture;
static void record(unsigned op) { trace[eventCount++] = op; }
static void address(void *p) { record((unsigned)p); }

u8 *hook_MsGetTargetList(int id, int *n) {
    record(1); record(id); *n = fixture % 9; return IDS;
}
void hook_func_01B11B20(void **p) {
    u8 *target = p[0]; int id = ((int *)p)[2];
    record(2); address(target); address(p[1]); record(id); record(((u8 *)p)[12]);
    *(int *)(target + 0x54) = id; *(void **)(target + 0x58) = IDS + id;
    *(u16 *)(target + 0x94) = ((u8 *)p)[12];
}
int hook_func_001B4E18(int id) { record(3); record(id); return (fixture & 16) && id == (fixture >> 1) % 8 ? 0x1084 : 0; }
static void position(void **p, int tag) {
    int i, id = *(int *)((u8 *)p[0] + 0x54);
    float *out = p[1];
    record(tag); address(p[0]);
    for (i = 0; i < 4; i++) out[i] = id * 1.5f + i;
}
void hook_func_01B11998(void **p) {
    position(p, 17);
    ((float *)p[1])[1] += 4.0f;
}
void hook_func_01B11810(void **p) { position(p, 4); }
void hook_func_01B11768(void **p) { position(p, 5); }
void hook_func_01B11AB0(void **p) {
    P6IVec *rotation = p[1];
    record(6); address(p[0]); address(rotation);
    rotation->x = 0;
    rotation->y = *(int *)((u8 *)p[0] + 0x54);
    rotation->z = 0;
}
void hook_func_002DD0B0(float *to, float *from) {
    int i;
    record(7); address(to); address(from);
    for (i = 0; i < 4; i++) to[i] = from[i];
}
static void pair(void **p, int tag) { record(tag); address(p[0]); address(p[1]); }
void hook_func_01B15578(void **p) { pair(p,8); }
void hook_func_01B160E0(void **p) { pair(p,9); }
void hook_func_01B11420(void **p) {
    u8 *target = p[0];
    pair(p,10);
    *(void **)(target + 0x50) = p[1];
    *(u16 *)(target + 0x94) |= 0x10;
}
void hook_func_01B16D98(void **p) {
    int i;
    record(11);
    for (i = 0; i < 6; i++) address(p[i]);
    ((P6Node *)p[0])->mark = 0xff;
}
void hook_func_01B16E20(P6Iter *visit) {
    record(12);
    address(visit->cur);
    record(visit->mark);
    visit->done = visit->cur->mark != visit->mark;
    visit->cur->mark = visit->mark;
    record(visit->done);
}
void hook_func_002DCF48(float *to, float *from) {
    int i; record(13); address(from);
    for (i = 0; i < 16; i++) to[i] = i % 5 == 0 ? 1.0f : 0.0f;
}
void hook_func_002DCE08(float *to, float *mat, float *from) {
    int i; record(14); address(to); address(from);
    for (i = 0; i < 4; i++) to[i] = mat[5*i % 16] * from[i];
}
int hook_MsGetChrScale(int id, float *v) { record(15); record(id); v[0] = id + 0.5f; return 0; }
float hook_func_00110AF0(void *character) { record(16); address(character); return 999.0f; }

static void init(unsigned k) {
    unsigned i; fixture = k; eventCount = 0;
    for (i = 0; i < AREA_SIZE; i++) AREA[i] = 0;
    ((void **)ARGS)[0] = AREA;
    ((void **)ARGS)[1] = k & 1 ? PARENT : 0;
    ((int *)ARGS)[2] = 74 + k; ((int *)ARGS)[3] = 18;
    ARGS[16] = k & 0x51;
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    *(float *)(ARGS + 20) = (int)(k % 11) - 5.0f;
#endif
    PARENT->last = k & 2 ? PARENT : (P6Node *)(AREA + 0x1870);
    for (i = 0; i < 8; i++) IDS[i] = i;
}
static int valid_drawables(unsigned count, unsigned first) {
    unsigned i;
    for (i = 0; i < count; i++) {
        const u8 *target = AREA + first + i * 0x290;
        if (*(void *const *)(target + 0x50) != target + 0xa0
            || !(*(const u16 *)(target + 0x94) & 0x10))
            return 0;
    }
    return 1;
}
static int valid(void) {
    unsigned count = fixture % 9;
#ifdef TARGET_GROUP_SPECIAL_CENTER
    unsigned special = (fixture >> 1) % 8;
    unsigned found = (fixture & 16) && special < count;
    float *center = (float *)(AREA + 0x16b0);
    float *saved = (float *)(AREA + 0xb0);
    return valid_drawables(count, 0xc0) && eventCount && *(int *)(AREA + 0x1720) == count
        && ((AREA[0x1734] >> 3) & 1) == found && center[3] == 1.0f
        && (!found || (saved[0] == 1.5f * special && saved[3] == 1.0f));
#else
    unsigned i;
    float *center = (float *)(AREA + 0x16a0);
    if (!valid_drawables(count, 0xb0) || !eventCount || *(int *)(AREA + 0x1710) != count || center[3] != 1.0f)
        return 0;
    for (i = 0; i < count; i++) {
        const u8 *target = AREA + 0xb0 + i * 0x290;
        if (*(const float *)(target + 0x28c) != -4.0f)
            return 0;
#ifdef TARGET_GROUP_HEIGHT_OFFSET
        if (((const P6Node *)(target + 0xa0))->mark != 0)
            return 0;
#endif
    }
    if (count) {
        float expectedY = 1.0f + 0.75f * (count - 1);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
        expectedY += *(float *)(ARGS + 20);
#endif
        if (!(center[1] >= expectedY - 0.0001f && center[1] <= expectedY + 0.0001f))
            return 0;
    }
    return 1;
#endif
}
static void call_original(void) { original(ARGS); }
static void call_trial(void) { trial(ARGS); }
#define original call_original
#define trial call_trial
#include "compare_effect.inc.c"
