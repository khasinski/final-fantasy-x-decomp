#include "common.h"

#define AREA ((u8 *)0xa00000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
#define AREA_SIZE 0x400
#define VERTEX_OFFSET 0x10000
#define MINIMUM ((float *)(AREA + 0x300))
#define MAXIMUM ((float *)(AREA + 0x310))
#define CENTER ((float *)(AREA + 0x320))

extern void original(void *, float *, float *, float *, float *);
extern void trial(void *, float *, float *, float *, float *);
extern void run_seeded(void (*)(void), u32);
static unsigned eventCount, trace[128], fixture;
static unsigned expectedFaces, processedFaces, badVertex;
static s16 expectedVertices[4][3][3];
static float expectedMin[3], expectedMax[3], expectedSum[3];
static unsigned bits(float value) {
    union { float value; unsigned word; } u;
    u.value = value;
    return u.word;
}
void hook_func_01B01A08(float *face, float *a, float *b, float *c) {
    int i;
    for (i = 0; i < 3; i++) {
        if (processedFaces >= expectedFaces || a[i] != expectedVertices[processedFaces][0][i]
            || b[i] != expectedVertices[processedFaces][1][i]
            || c[i] != expectedVertices[processedFaces][2][i])
            badVertex = 1;
        trace[eventCount++] = bits(a[i]);
        trace[eventCount++] = bits(b[i]);
        trace[eventCount++] = bits(c[i]);
        face[i] = a[i] - b[i] + c[i];
    }
    face[3] = 0.0f;
    processedFaces++;
}
void hook_func_002DCFD8(float *out, float *in, float divisor) {
    int i;
    trace[eventCount++] = bits(divisor);
    if (divisor)
        for (i = 0; i < 3; i++) out[i] = in[i] / divisor;
}
void hook_func_002DCEC8(float *out, float *in) {
    int i;
    for (i = 0; i < 3; i++) trace[eventCount++] = bits(in[i]);
}
static void init(unsigned k) {
    unsigned i, j, face, count = k % 5;
    u8 *batch = AREA + 0x40;
    /* Exercise low indices, the signed boundary, and the final unsigned index. */
    unsigned bank = (k >> 3) & 3;
    unsigned base = bank < 2 ? bank * 0x7ff8 : 0x8000 + (bank - 2) * 0x7ff0;
    s16 *verts = (s16 *)(AREA + VERTEX_OFFSET);
    fixture = k;
    eventCount = expectedFaces = processedFaces = badVertex = 0;
    for (i = 0; i < AREA_SIZE; i++) AREA[i] = 0;
    for (j = 0; j < 3; j++) {
        expectedMin[j] = 20000.0f;
        expectedMax[j] = -20000.0f;
        expectedSum[j] = 0.0f;
    }
    ((int *)AREA)[1] = 0x40;
    ((int *)AREA)[2] = VERTEX_OFFSET;
    *(s16 *)(AREA + 0x10) = count;
    for (i = 0; i < 16; i++)
        for (j = 0; j < 3; j++) {
            int value = (int)(i*11 + j*7 + k) % 31 - 15;
            if ((k & 64) && i == j) value = j & 1 ? 32767 : -32768;
            verts[3*(base+i) + j] = value;
        }
    for (face = 0; face < count;) {
        unsigned n = (k & 1) && count - face >= 2 ? 2 : 1;
        unsigned active = !((k & 2) && face == 0);
        batch[1] = active ? 3 : 1;
        *(s16 *)(batch + 2) = n;
        batch += 16;
        if (active) {
            for (i = 0; i < n; i++) {
                for (j = 0; j < 3; j++) {
                    unsigned axis, index = base + (k + (face+i)*3 + (k & 4 ? j : 0)) % 16;
                    *(u16 *)(batch + 12 + j*2) = index;
                    for (axis = 0; axis < 3; axis++) {
                        float coord = verts[3*index + axis];
                        expectedVertices[expectedFaces][j][axis] = verts[3*index + axis];
                        if (coord < expectedMin[axis]) expectedMin[axis] = coord;
                        if (coord > expectedMax[axis]) expectedMax[axis] = coord;
                        expectedSum[axis] += coord;
                    }
                }
                expectedFaces++;
                batch += 40;
            }
        }
        face += n;
    }
}
static int valid(void) {
    unsigned axis;
    float divisor = (fixture % 5) * 3.0f;
    if (badVertex || processedFaces != expectedFaces) return 0;
    if (eventCount < 4 || trace[eventCount-4] != bits(divisor)) return 0;
    for (axis = 0; axis < 3; axis++) {
        float center = divisor ? expectedSum[axis] / divisor : 0.0f;
        if (MINIMUM[axis] != expectedMin[axis] || MAXIMUM[axis] != expectedMax[axis]
            || CENTER[axis] != center) return 0;
    }
    return 1;
}
static void call_original(void) { original(AREA, MINIMUM, MAXIMUM, CENTER, 0); }
static void call_trial(void) { trial(AREA, MINIMUM, MAXIMUM, CENTER, 0); }
#define original call_original
#define trial call_trial
#include "compare_effect.inc.c"
