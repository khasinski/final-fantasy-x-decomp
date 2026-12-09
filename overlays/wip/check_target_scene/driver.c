#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x200
#define ARG ((Task *)AREA)
#define WORK (AREA + 0x80)
#define WORD(p, n) (*(u32 *)((u8 *)(p) + (n)))
#define DATA(addr) ((u8 *)0x##addr)
extern void original(Task *), trial(Task *), run_seeded(void (*)(void), u32);
static unsigned trace[128], eventCount, fixture, errors, checks, positions, draws, releases;
static unsigned states[8] = {0, 10, 11, 30, 20, 21, 10000, 99};
static void event(u32 v) {
    if (eventCount < 128)
        trace[eventCount++] = v;
    else
        errors++;
}
static u32 bits(float f) {
    union { float f; u32 u; } result;
    result.f = f;
    return result.u;
}
static void args(unsigned id, void *p, unsigned n) {
    unsigned i;
    event(id);
    for (i = 0; i < n; i++)
        event(WORD(p, 4 * i));
}
void hook_func_01B22798(void *p) { args(1, p, 3); event(((u8 *)p)[12]); }
void hook_func_01B211E8(void *p) { args(2, p, 4); event(((u8 *)p)[16]); }
void hook_func_01B1ECC0(void *p) { args(3, p, 2); }
void hook_func_01B25538(void *p) { args(4, p, 2); }
void hook_func_01B25668(void *p) { args(5, p, 3); }
void hook_func_01B266C0(void *p) { args(6, p, 4); }
void hook_func_01B2B428(void *p) { args(7, p, 6); }
void hook_func_01B2B3F0(void *p) { args(8, p, 2); }
void hook_func_01B25748(void *p) { args(9, p, 4); }
void hook_func_01B1EF20(void *p) { args(10, p, 1); releases++; }
void hook_func_01B1ED28(void *p) { args(11, p, 1); releases++; }
void hook_func_01B213C8(void *p) { args(12, p, 1); releases++; }
void hook_func_01B212F8(void *p) { args(13, p, 1); releases++; }
void hook_func_01B22940(void *p) { args(14, p, 1); releases++; }
void hook_func_01B22838(void *p) { args(15, p, 1); releases++; }
void hook_func_01B2CCF0(void *p) { args(16, p, 1); releases++; }
void hook_func_01B1A2D0(void *a, void *b) { event(17); event((u32)a); event((u32)b); }
void hook_func_01B1AFD8(void *a, void *b, void *c, void *d) {
    event(18); event((u32)a); event((u32)b); event((u32)c); event((u32)d);
}
void hook_func_01B1C758(void *a, void *b, void *c, void *d) {
    event(19); event((u32)a); event((u32)b); event((u32)c); event((u32)d);
}
void hook_func_01B1CC08(void *a, void *b) { event(20); event((u32)a); event((u32)b); }
void hook_func_002DD0B0(float *out, const float *in) {
    int i;
    for (i = 0; i < 4; i++)
        out[i] = in[i];
}
int hook_MsEffectGetTargetFlag(int id) {
    checks++;
    event(id);
    return ((fixture >> 3) & 3) != 0 && ((id + (fixture >> 3)) & 1);
}
void hook_MsGetChrBtlPos(int id, float *out) {
    positions++;
    event(0x100 + id);
    out[0] = (float)id;
    out[1] = -2.0f * id;
    out[2] = 4.0f + id;
    out[3] = 1.0f;
}
void hook_func_01B1DC80(void *a, void *b, float *center, void *d, void *e) {
    int i;
    event(21); event((u32)a); event((u32)b); event((u32)d); event((u32)e);
    for (i = 0; i < 4; i++)
        event(bits(center[i]));
    if (center[3] != 1.0f)
        errors++;
    draws++;
}
static void init(unsigned k) {
    static unsigned frames[] = {39, 40, 51, 52, 101, 102, 297, 298, 299};
    unsigned i, state = states[k & 7], frame = frames[(k >> 3) % 9];
    fixture = k;
    eventCount = errors = checks = positions = draws = releases = 0;
    for (i = 0; i < AREA_SIZE; i++)
        AREA[i] = 0;
    ARG->task = AREA + 0x40;
    ARG->work = (SceneController *)WORK;
    WORD(WORK, 0x18) = state;
    WORD(WORK, 0x1c) = state == 20 && (k >> 3) > 4 ? 298 : frame;
    WORD(WORK, 0x20) = (int)((k >> 3) % 3) - 1;
    WORD(WORK, 0x648) = k & 8 ? 20000 : 0;
    for (i = 0; i < 0x80; i++)
        DATA(01B00B50)[i] = 0;
    WORD(DATA(01B00640), 0) = 0x1234;
    WORD(DATA(01B00730), 0) = 0x5678;
    WORD(DATA(01B00C10), 0x58) = 0x3f;
    WORD(DATA(01B00734), 0) = (int)((k >> 3) % 7) - 1;
    for (i = 0; i < 6; i++)
        DATA(01B00740)[i] = (u8)(i + (k >> 3));
    for (i = 0; i < 4; i++)
        ((float *)DATA(01B00870))[i] = (float)(i + 2);
}
static int valid(void) {
    int count = (int)WORD(DATA(01B00734), 0);
    if (draws && (checks != (count > 0 ? (unsigned)count : 0) || positions > checks))
        return 0;
    if (releases != (unsigned)((fixture & 8) && ((fixture & 7) == 6 ||
        ((fixture & 7) == 5 && (fixture >> 3) % 3 <= 1)) ? 7 : 0))
        return 0;
    return !errors;
}
static void record(void) {
    unsigned i;
    for (i = 0x30; i <= 0x6c; i += 4)
        event(WORD(DATA(01B00B50), i));
}
static void retail_call(void) { original(ARG); record(); }
static void trial_call(void) { trial(ARG); record(); }
#define original retail_call
#define trial trial_call
#include "compare_effect.inc.c"
