#include "common.h"

typedef union { float f[4]; u32 w[4]; s16 h[8]; } Word;
typedef struct { Word position, velocity; } Particle;
typedef struct { int count; u32 pad[3]; Particle particles[49]; } Ring;
extern void original(Ring *, float *), trial(Ring *, float *);
extern void *CONTEXT;
static Ring ring __attribute__((aligned(16)));
static float matrix[16] __attribute__((aligned(16)));
#define BUFFER ((u8 *)0x70000000)
#define CHANNEL ((volatile u32 *)0x1000a000)
#define REPORT ((volatile u32 *)0xb00000)
#define SNAP ((u8 *)0xc00000)
static unsigned calls, errors;

void *hook_func_002B3888(int size)
{
    errors |= size != 0x1100 || calls != 0;
    calls++;
    return BUFFER;
}

void hook_func_002DA610(int a, int b)
{
    errors |= a != 0 || b != 0 || (calls != 1 && calls != 3);
    while (CHANNEL[0] & 0x100) {}
    calls++;
}

void hook_func_002DBA28(void *context, void *setup)
{
    errors |= context != CONTEXT || setup != (void *)0xf0001000 || calls != 2;
    calls++;
}

void hook_func_002B39C0(int size)
{
    errors |= size != 0x1100 || calls != 4;
    calls++;
}

static int initial_frame(int k, int i)
{
    return k % 3 == 0 ? 0 : (k + i) % 38 - 2;
}

static int valid_packets(int k)
{
    int i, active = 0, bank;
    int submitted[2], indices[49];
    submitted[0] = submitted[1] = 0;
    for (i = 0; i < 49; i++) {
        int frame = initial_frame(k, i);
        /* The EE zero-extends the count load. Each negative fixture count enters once
           before the first 32-bit decrement sign-extends the result. */
        int visited = i < ring.count || (ring.count < 0 && i == 0);
        int updated = visited && frame < 32;
        if (ring.particles[i].velocity.h[6] != frame + updated)
            return 0;
        if (updated)
            indices[active++] = i;
    }
    for (i = 0; i < active; i += 16)
        submitted[(i / 16) & 1] = active - i < 16 ? active - i : 16;
    for (bank = 0; bank < 2; bank++) {
        u8 *tag = BUFFER + bank * 0x800;
        int n = submitted[bank], first, j, lane;
        if (n) {
            first = (active - 1) / 16;
            if ((first & 1) != bank)
                first--;
            first *= 16;
            for (j = 0; j < n; j++) {
                int index = indices[first + j];
                int frame = initial_frame(k, index);
                u32 packed = 0x55887766U + index;
                u32 *rgba = (u32 *)(tag + 32 + j * 32);
                s32 *xyz = (s32 *)(rgba + 4);
                for (lane = 0; lane < 3; lane++) {
                    float moved = (float)(17 * index - 11 * lane + k) +
                                  (float)(lane - 2) * 0.25f;
                    float translated = moved + 16 * matrix[12 + lane];
                    if (rgba[lane] != ((packed >> (8 * lane)) & 255) ||
                        ring.particles[index].position.f[lane] != moved ||
                        xyz[lane] != (s32)translated)
                        return 0;
                }
                if (rgba[3] != (u8)(8 * (frame < 16 ? frame : 32 - frame)) ||
                    xyz[3] != 0)
                    return 0;
            }
        }
        if (tag[16] != n || tag[0] != (n ? n * 2 + 1 : 0))
            return 0;
    }
    return 1;
}

static void prepare(int k)
{
    int i, j;
    static int counts[] = {-9, -1, 0, 1, 15, 16, 17, 31, 32, 33, 48};
    calls = errors = 0;
    CONTEXT = &ring;
    for (i = 0; i < 0x1100; i++)
        BUFFER[i] = 0;
    for (i = 0; i < 16; i++)
        matrix[i] = i % 5 == 0 ? 1.0f : 0.0f;
    matrix[12] = (float)(k % 7);
    ring.count = counts[k % (sizeof(counts) / sizeof(counts[0]))];
    for (i = 0; i < 49; i++) {
        Particle *p = &ring.particles[i];
        for (j = 0; j < 3; j++) {
            p->position.f[j] = (float)(17 * i - 11 * j + k);
            p->velocity.f[j] = (float)(j - 2) * 0.25f;
        }
        p->position.w[3] = 0x55887766U + i;
        p->velocity.w[3] = 0;
        p->velocity.h[6] = initial_frame(k, i);
    }
}

void runTests(void)
{
    int k, pass, i, changes;
    REPORT[3] = 0x1111;
    while (!REPORT[2000]) {}
    for (k = 0; k < 128; k++) {
        for (pass = 0; pass < 2; pass++) {
            u8 *snapshot = SNAP + pass * 0x2000;
            REPORT[1] = k;
            REPORT[2] = pass;
            prepare(k);
            if (pass)
                trial(&ring, matrix);
            else
                original(&ring, matrix);
            for (i = 0; i < sizeof(ring); i++)
                snapshot[i] = ((u8 *)&ring)[i];
            for (i = 0; i < 0x1100; i++)
                snapshot[sizeof(ring) + i] = BUFFER[i];
            if (calls != 5 || errors || !valid_packets(k))
                REPORT[9 + 2*k] = 0xffffffff;
        }
        if (REPORT[2001] && k == 127)
            SNAP[0x2010] ^= 1;
        changes = 0;
        for (i = 0; i < sizeof(ring) + 0x1100; i++) {
            if (SNAP[i] != SNAP[0x2000 + i]) {
                if (!changes)
                    REPORT[8 + 2*k] = i;
                changes++;
            }
        }
        REPORT[9 + 2*k] |= changes;
    }
    REPORT[0] = 0x600d;
}
