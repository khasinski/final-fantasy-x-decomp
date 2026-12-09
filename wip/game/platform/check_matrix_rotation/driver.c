#include "common.h"

typedef void (*Rotate)(void *, void *, float);
extern void original_z(void *, void *, float), original_x(void *, void *, float), original_y(void *, void *, float);
extern void func_002DD1C8(void *, void *, float), func_002DD270(void *, void *, float), func_002DD318(void *, void *, float);
extern void original_all(void *, void *, float *), func_002DD3C0(void *, void *, float *);
extern const u32 retail_coefficients[4];

static Rotate original[] = {original_z, original_x, original_y};
static Rotate trial[] = {func_002DD1C8, func_002DD270, func_002DD318};
static float buffers[2][48] __attribute__((aligned(16)));

void runTests(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *report = (volatile u32 *)0xb00000;
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *coefficients = (volatile u32 *)0x566300;
    int i, k, pass;
    report[3] = 0x1111;
    while (!report[2000]) {}
    for (i = 0; i < 4; i++) coefficients[i] = retail_coefficients[i];
    for (k = 0; k < 768; k++) {
        int axis = k % 4, layout = k / 4 % 4, seed = k / 16;
        int src_off = layout == 3 ? 8 : 4;
        int dst_off = layout == 0 ? 24 : layout == 2 ? 8 : 4;
        float angles[3];
        int changes = 0;
        report[1] = k;
        for (i = 0; i < 3; i++)
            angles[i] = ((seed + i * 13) % 47 - 23) * 0.125f;
        for (pass = 0; pass < 2; pass++) {
            float *buf = buffers[pass];
            report[2] = pass;
            for (i = 0; i < 48; i++)
                buf[i] = (float)((i * 43 + seed * 31) % 149 - 74) * 0.25f;
            if (axis < 3)
                (pass ? trial : original)[axis](buf + dst_off, buf + src_off, angles[axis]);
            else
                (pass ? func_002DD3C0 : original_all)(buf + dst_off, buf + src_off, angles);
        }
        if (report[2001] && k == 767) ((u8 *)buffers[1])[16] ^= 1;
        for (i = 0; i < sizeof(buffers[0]); i++) {
            if (((u8 *)buffers[0])[i] != ((u8 *)buffers[1])[i]) {
                if (!changes) report[8 + k*2] = i;
                changes++;
            }
        }
        report[9 + k*2] = changes;
    }
    report[0] = 0x600d;
}
