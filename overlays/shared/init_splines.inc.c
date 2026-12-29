/* Initialize the sixteen cubic splines used by the fading particle effect. */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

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
extern void **GET_RESOURCE(void *, int);
extern void GET_ANGLES(float *, float *, float *);
extern float op_random(float), op_random_p(float);
extern int rand(void);
extern void INIT_RENDER(void *, void *, float *);
extern void UPDATE_SPLINES(void), QUEUE_UPDATE(u8 *);
extern u8 *CREATE_UPDATE(void (*)(void));
extern void INIT_TRACK(void *, int, int, float, float);

/* Scale xyz in place, preserving the homogeneous component. */
static inline void scale_xyz(float *v, float factor) {
    OVL_SCALE_XYZ_INPLACE(v, factor);
}

static inline void copy_vec(float *dst, float *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void INIT_SPLINES(void) {
    Matrix identity, temp, facing;
    Vec start, end, angles, offset, bend, rotated;
    void *resource;
    Spline *s;
    u8 *effect;
    float *offsetPtr, *origin;
#ifdef SPLINE_HEIGHT_JITTER
    float *bendPtr, *track, *anglesPtr;
#else
    float *anglesPtr, *track;
#endif
    int i;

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
    offsetPtr = offset;
    sceVu0ApplyMatrix(start, temp, offsetPtr);
    VU0_ADD_XYZ(start, start, effect + 0xF60);
    origin = (float *)(effect + 0xFC0);
    track = (float *)(effect + TRACK_OFFSET);
    start[1] -= 10.0f;
    resource = *GET_RESOURCE(RESOURCES, 4);
    sceVu0UnitMatrix(facing);
    facing[10] = 0.5f;
    sceVu0RotMatrixY(facing, facing, *(float *)(effect + 0xFB4));

    anglesPtr = angles;
#ifdef SPLINE_HEIGHT_JITTER
    bendPtr = bend;
#endif
    for (i = 15; i >= 0; s++, i--) {
        SplineBody *body = &s->body;
        int frames;
#ifdef SPLINE_HEIGHT_JITTER
        offset[1] = op_random(20.0f);
#endif
        offset[2] = op_random(50.0f);
        sceVu0RotMatrixY(temp, identity, op_random(3.1415927f));
        sceVu0MulMatrix(temp, facing, temp);
        sceVu0ApplyMatrix(end, temp, offsetPtr);
        VU0_ADD_XYZ(end, end, origin);
        end[3] = 1.0f;
        copy_vec(s->start, start);
        copy_vec(s->body.points[2], end);
        OVL_SUB_XYZ(body, end, start);
        scale_xyz(body->points[0], 0.1f);
        VU0_ADD_XYZ(body, body, start);
        GET_ANGLES(anglesPtr, start, end);
        sceVu0RotMatrixZ(temp, identity, op_random(3.1415927f));
        sceVu0RotMatrixX(temp, temp, angles[0]);
        sceVu0RotMatrixY(temp, temp, angles[1]);
        bend[1] = op_random_p(100.0f);
#ifndef SPLINE_HEIGHT_JITTER
        sceVu0ApplyMatrix(rotated, temp, bend);
#else
        sceVu0ApplyMatrix(rotated, temp, bendPtr);
#endif
        VU0_ADD_XYZ(body, body, rotated);
        body->points[0][3] = 1.0f;
        copy_vec(s->body.points[1], (float *)body);

        frames = rand() % 6 + 20;
        body->duration = frames;
        body->remaining = frames;
        INIT_RENDER(s->body.render, resource, start);
        body->color[4] = 64;
        body->count = 50;
        body->opacity = 0.75f;
        body->scale = 2.0f;
        body->color[0] = 32;
        body->color[1] = 32;
        body->color[2] = 128;
        body->color[3] = 128;
        body->color[5] = 0;
        body->color[6] = 32;
        body->color[7] = 0;
    }
    QUEUE_UPDATE(CREATE_UPDATE(UPDATE_SPLINES));
    INIT_TRACK(track, 20, 45, 0.5f, 0.5f);
    track[4] = 0.6f;
}
