/* Initialize the sixteen cubic splines used by the fading particle effect. */
#include "vu0.h"

typedef float Vec[4];
typedef float Matrix[16];

typedef struct {
    Vec points[3];
    u8 pad40[RENDER_OFFSET - 0x40], render[0x210];
    u8 color[8], pad3A8[4];
    float scale, opacity;
    u8 pad3B4[4];
    int count, pad3BC, remaining, duration, fade, pad3CC;
} SplineBody;

typedef struct {
    Vec start;
    SplineBody body;
} Spline;

extern u8 *WORK;
extern u8 RESOURCES[];
extern void sceVu0UnitMatrix(float *), sceVu0RotMatrixY(float *, float *, float);
extern void sceVu0RotMatrixZ(float *, float *, float), sceVu0RotMatrixX(float *, float *, float);
extern void sceVu0ApplyMatrix(float *, float *, float *), sceVu0MulMatrix(float *, float *, float *);
extern int *GET_RESOURCE(void *, int);
extern void GET_ANGLES(float *, float *, float *);
extern float op_random(float), op_random_p(float);
extern int func_002EFD78(void);
extern void INIT_RENDER(void *, int, float *);
extern void UPDATE_SPLINES(void), QUEUE_UPDATE(u8 *);
extern u8 *CREATE_UPDATE(void (*)(void));
extern void INIT_TRACK(void *, int, int, float, float);

/* Add or subtract xyz in VU0 while preserving the first vector's w. */
#define VEC_OP(op, dst, a, b)                                                                      \
    __asm__ volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\t" op                                   \
                     ".xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"                                      \
                     :                                                                             \
                     : "r"(dst), "r"(a), "r"(b)                                                    \
                     : "memory")

/* Scale xyz in place, preserving the homogeneous component. */
#define SCALE_XYZ(control, factor)                                                                 \
    __asm__ volatile("lqc2 $vf1,0(%0)\n\tqmtc2 %1,$vf2\n\tvmulx.xyz "                              \
                     "$vf1,$vf1,$vf2x\n\tsqc2 $vf1,0(%0)"                                          \
                     :                                                                             \
                     : "r"(control), "r"(factor)                                                   \
                     : "memory")

static inline void copy_vec(float *dst, float *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void INIT_SPLINES(void) {
    Matrix identity, temp, facing;
    Vec start, end, angles, offset, bend, rotated;
#ifndef SPLINE_HEIGHT_JITTER
    int color;
#endif
    int resource;
    Spline *s;
#ifndef SPLINE_HEIGHT_JITTER
    float *offsetPtr;
    /* DEBT(REG): Keep rotatedPtr in $22 for the assignment from rotated. */
    register float *rotatedPtr __asm__("$22");
    float *origin, *anglePtr, *track, *bendPtr;
#else
    float *origin;
#endif
    u8 *effect;
    SplineBody *body;
#ifdef SPLINE_HEIGHT_JITTER
    float *bendPtr;
    float *track;
    float *anglePtr;
#endif
    /* DEBT(REG): Keep i in $23 for the test (i = 15; i >= 0; s++, body = (SplineBody *)((u8 *)body + sizeof(Spline)), i--). */
    register int i __asm__("$23");
    effect = WORK;
    s = (Spline *)(effect + SPLINE_ARRAY);
    sceVu0UnitMatrix(identity);
    offset[3] = 1.0f;
    bend[3] = 1.0f;
    offset[2] = -8.0f;
    offset[0] = 0.0f;
/* The jittered version first assigns y inside the loop, after the initial transform. */
#ifndef SPLINE_HEIGHT_JITTER
    offset[1] = 0.0f;
#endif
    bend[0] = 0.0f;
    bend[2] = 0.0f;
    sceVu0RotMatrixY(temp, identity, *(float *)(effect + 0xFB4));
#ifndef SPLINE_HEIGHT_JITTER
    offsetPtr = offset;
#endif
    sceVu0ApplyMatrix(start, temp, OFFSET_VECTOR);
    VEC_OP("vadd", start, start, effect + 0xF60);
    origin = (float *)(effect + 0xFC0);
    track = (float *)(effect + TRACK_OFFSET);
    start[1] -= 10.0f;
    body = &s->body;
    resource = *GET_RESOURCE(RESOURCES, 4);
#ifndef SPLINE_HEIGHT_JITTER
    color = 32;
#endif
    sceVu0UnitMatrix(facing);
    facing[10] = 0.5f;
    sceVu0RotMatrixY(facing, facing, *(float *)(effect + 0xFB4));

    anglePtr = angles;
#ifndef SPLINE_HEIGHT_JITTER
    rotatedPtr = rotated;
#endif
    bendPtr = bend;
    for (i = 15; i >= 0; s++, body = (SplineBody *)((u8 *)body + sizeof(Spline)), i--) {
        int frames;
        /* DEBT(REG): Keep factor in SCALE_REGISTER for the assignment from 0x3DCCCCCD. */
        register int factor __asm__(SCALE_REGISTER);
#ifdef SPLINE_HEIGHT_JITTER
        offset[1] = op_random(20.0f);
#endif
        offset[2] = op_random(50.0f);
        sceVu0RotMatrixY(temp, identity, op_random(3.1415927f));
        sceVu0MulMatrix(temp, facing, temp);
        sceVu0ApplyMatrix(end, temp, OFFSET_VECTOR);
        VEC_OP("vadd", end, end, origin);
        end[3] = 1.0f;
        copy_vec(s->start, start);
        copy_vec(s->body.points[2], end);
        VEC_OP("vsub", body, end, start);
        factor = 0x3DCCCCCD;
        SCALE_XYZ(body, factor);
        VEC_OP("vadd", body, body, start);
        GET_ANGLES(anglePtr, start, end);
        sceVu0RotMatrixZ(temp, identity, op_random(3.1415927f));
        sceVu0RotMatrixX(temp, temp, angles[0]);
        sceVu0RotMatrixY(temp, temp, angles[1]);
        bend[1] = op_random_p(100.0f);
#ifndef SPLINE_HEIGHT_JITTER
        /* DEBT(ORDER): Keep rotatedPtr live across this point with offset[2] available. */
        __asm__("" : "+r"(rotatedPtr) : "m"(offset[2]), "r"(color));
#endif
        sceVu0ApplyMatrix(ROTATED_VECTOR, temp, bendPtr);
        VEC_OP("vadd", body, body, ROTATED_VECTOR);
        body->points[0][3] = 1.0f;
        copy_vec(s->body.points[1], (float *)body);

#ifndef SPLINE_HEIGHT_JITTER
#endif
        frames = func_002EFD78() % 6 + 20;
        body->duration = frames;
        body->remaining = frames;
        INIT_RENDER(s->body.render, resource, start);
        body->color[4] = 64;
        body->count = 50;
        body->opacity = 0.75f;
        body->scale = 2.0f;
        body->color[0] = COLOR_COMPONENT;
        body->color[1] = COLOR_COMPONENT;
        body->color[2] = 128;
        body->color[3] = 128;
        body->color[5] = 0;
        body->color[6] = COLOR_COMPONENT;
        body->color[7] = 0;
    }
    QUEUE_UPDATE(CREATE_UPDATE(UPDATE_SPLINES));
    INIT_TRACK(track, 20, 45, 0.5f, 0.5f);
    track[4] = 0.6f;
}
