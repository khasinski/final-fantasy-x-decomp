#include "ffx/mdc_model.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x1000
#define WORK (AREA + 0xd00)
#define DIRECTION ((float *)(AREA + 0xe00))
#define ORIGIN ((float *)(AREA + 0xe10))
#define RESULT ((float *)(AREA + 0xe20))
#define HIT (*(int *)(AREA + 0xe30))
#define MODE (*(int *)(AREA + 0xe34))

extern int original(void *, float *, float *, float *, int);
extern int trial(void *, float *, float *, float *, int);
extern void run_seeded(void (*procedure)(void), u32 seed);
static u32 eventCount, trace[64], fixture;
static unsigned allocs, releases;
static void note(unsigned v) { trace[eventCount++] = v; }

void *hook_func_002B3888(int size) {
    allocs++;
    note(size);
    return WORK;
}
void hook_func_002B39C0(int size) {
    releases++;
    note(size);
}
void hook_func_002DD0B0(float *to, float *from) {
    int i;
    for (i = 0; i < 4; i++) to[i] = from[i];
}
void hook_func_002DD0C0(float *to, float *from) {
    int i;
    note((u8 *)from - AREA);
    for (i = 0; i < 16; i++) to[i] = from[i];
}
/* The fixtures use rigid translations, whose inverse negates the offset. */
void hook_func_002DCF48(float *to, float *from) {
    int i;
    for (i = 0; i < 16; i++) to[i] = from[i];
    for (i = 12; i < 15; i++) to[i] = -from[i];
}
void hook_func_002DCE08(float *to, float *mat, float *from) {
    int i;
    for (i = 0; i < 4; i++)
        to[i] = from[0]*mat[i] + from[1]*mat[4+i] + from[2]*mat[8+i] + from[3]*mat[12+i];
}

static void mesh(unsigned n, unsigned k) {
    MdcModelEntry *record = &((MdcHdr *)AREA)->entries[n];
    u8 *block = AREA + 0x100 + 0x380 * n;
    u8 *packet = block + 0x20;
    float (*v)[4] = (float (*)[4])(block + 0x160);
    float *matrix = (float *)(block + 0x240);
    int i, j;
    int count = k % 16 == 2 ? 0 : (k % 16 == 3 ? -1 : 2);
    record->pkt = block;
    record->mat = matrix;
    ((int *)block)[1] = 0x20;
    ((int *)block)[2] = 0x160;
    packet[1] = k % 16 == 1 ? 12 : 16;
    *(short *)(packet + 2) = count;
    for (i = 0; i < 2; i++) {
        unsigned short *index = (unsigned short *)(packet + 32 + 28 * i);
        index[0] = 3*i;
        index[1] = 3*i + (k % 16 == 14 ? 2 : 1);
        index[2] = 3*i + (k % 16 == 14 ? 1 : 2);
        for (j = 0; j < 3; j++) {
            v[3*i+j][0] = j == 1 ? 3.0f : 0.0f;
            v[3*i+j][1] = j == 2 ? 3.0f : 0.0f;
            v[3*i+j][2] = (float)i * 0.25f;
            v[3*i+j][3] = 1.0f;
        }
    }
    packet += 32 + (count > 0 ? 28*count : 0);
    if (k % 16 == 4) {
        packet[1] = 16;
        *(short *)(packet + 2) = 1;
        ((unsigned short *)(packet + 32))[0] = 3;
        ((unsigned short *)(packet + 32))[1] = 4;
        ((unsigned short *)(packet + 32))[2] = 5;
        packet += 60;
    }
    packet[1] = 255;
    for (i = 0; i < 16; i++) matrix[i] = (i % 5 == 0);
    matrix[12] = (float)n * 0.25f;
    matrix[14] = (float)n * 0.125f;
}

static void init(unsigned k) {
    int i;
    fixture = k;
    eventCount = allocs = releases = 0;
    for (i = 0; i < AREA_SIZE; i++) AREA[i] = 0;
    ((MdcHdr *)AREA)->count = (k % 16 == 0 ? 0 : 1 + ((k >> 5) & 1)) + ((k & 16) ? 256 : 0);
    mesh(0, k);
    mesh(1, k);
    MODE = (k >> 4) & 1;
    ORIGIN[0] = k % 16 == 5 ? -1.0f : k % 16 == 6 ? 4.0f : 0.5f;
    ORIGIN[1] = k % 16 == 7 ? -1.0f : k % 16 == 8 ? 4.0f : 0.5f;
    ORIGIN[2] = k % 16 == 9 ? -2.0f : k % 16 == 10 ? 2.0f : 0.5f;
    ORIGIN[3] = 8.0f;
    DIRECTION[0] = k % 16 == 11 ? 1.0f : 0.0f;
    DIRECTION[2] = k % 16 == 11 ? 0.0f : k % 16 == 12 ? -1.0f : 1.0f;
    if (k & 64) DIRECTION[2] *= 2.0f;
    DIRECTION[3] = 4.0f;
    for (i = 0; i < 4; i++) RESULT[i] = 123.0f;
}
static void invoke_original(void) { HIT = original(AREA, DIRECTION, ORIGIN, RESULT, MODE); }
static void invoke_trial(void) { HIT = trial(AREA, DIRECTION, ORIGIN, RESULT, MODE); }
static int valid(void) {
    int shape = fixture % 16;
    if (allocs != 1 || releases != 1 || HIT != *(int *)(WORK + 0xd4)) return 0;
    if (shape < 4 || (shape >= 5 && shape <= 8)) return !HIT && RESULT[0] == 123.0f;
    if (shape == 4 || shape == 13 || shape == 15)
        return HIT == 1 && RESULT[0] == 0.5f && RESULT[1] == 0.5f && RESULT[3] == 1.0f
            && RESULT[2] == (MODE ? 0.25f + 0.125f*(AREA[4]-1) : 0.0f);
    return 1;
}
#define original invoke_original
#define trial invoke_trial
#include "compare_effect.inc.c"
