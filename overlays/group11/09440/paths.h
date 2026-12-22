#ifndef FFX_09440_PATHS_H
#define FFX_09440_PATHS_H

#include "vu0.h"
#include "p8_types.h"

typedef float Vec[4];

/* INLINE_ASM: The EE copies one aligned XYZW point through a3 in both path builders.
 * DEBT(FAKE): Keep the handwritten lq/sq pair together. Separate loads and stores
 * change address scheduling at the control points. */
static __inline__ void copyPathPoint(Vec dst, const Vec src)
{
    __asm__ volatile ("lq $7, 0(%1)\n\tsq $7, 0(%0)"
                      : : "r"(dst), "r"(src) : "$7", "memory");
}

/* Subtract the start point from the endpoint using VU0 XYZ lanes. */
#define VECTOR_DELTA(out, start, end) \
    __asm__ volatile ("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\t" \
    "vsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
    : : "r"(out), "r"(end), "r"(start) : "memory")

/* Scale XYZ by the low lane of the interpolation factor. */
#define SCALE_VECTOR(out, t, clobbers...) \
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\tqmtc2.ni %1, $vf2\n\t" \
    "vmulx.xyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" \
    : : "r"(out), "r"(t) : clobbers)

static __inline__ void addStart(float *out, float *start)
{
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\t"
                      "vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                      : : "r"(out), "r"(start) : "memory");
}

typedef struct {
    Vec control[5];
    Vec endCopy[2];
    u8 pad70[0x20];
    int delay, frames, mode, center;
} PathSpline;

typedef struct {
    P8PObj moving, impact;
    u8 sprite[0x210];
    u8 color[4];
    u8 pad474[12];
    float scale;
    u8 pad484[4];
    int intensity, pad48c;
    Vec startCopy;
    PathSpline spline;
} CurvedPath;

typedef struct {
    P8PObj objects[10];
    Vec origin;
    u8 padBF0[0x10];
    u8 effect[0x220];
    P8EffectTrack tracks[3];
    u8 padEE0[0x60];
    u8 attachment[0x40];
    CurvedPath paths[4];
    float angle;
    int characterKey;
    int ready;
} EffectWork;

typedef union { Vec f; u32 w[4]; } ScratchVector;

typedef struct { ScratchVector point, offset, rotation; } PathFrame;

typedef struct {
    u8 pad00[0x14];
    CurvedPath *work;
} PathTask;

extern EffectWork *D_01B0A2C0;
extern P8PppMgr D_01B0A1F8;
void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void effect_screen_fade_gray_start(P8EffectTrack *, float, float, int, int);
void func_01B01FF0(PathTask *);

#endif
