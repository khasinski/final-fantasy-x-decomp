#include "shape_draw.h"
#include "transform_point.h"
#include "vu0.h"

typedef struct {
    float points[4][4];
    float tangents[4][4];
    void *shape;
    u8 segments, samples, mode, pad87;
    s16 frame, duration;
    u32 color, colorStep;
    float scale, scaleStep, scaleAccel, spacing;
    u8 padA4[12];
} Curve;

extern Curve D_01B0F590[32];
extern float D_006A3970[4][4], D_006A3A70[4][4];
extern void func_002DD128(void *);
extern void func_002B5FE8(void *, void *, void *, int, float);
extern void *func_002CD590(void *, ShapeDraw *);
extern int func_002EC198(double, double);

#define DRAW_POINT(limit)                                                                          \
    {                                                                                              \
        int cmp = func_002EC198(t, limit);                                                         \
        /* DEBT(REG): Keep sample in $f12 for the assignment from t. */ \
        register float sample __asm__("$f12");                                                     \
        /* DEBT(REG): Keep arg in $4 for the assignment from v. */ \
        register float *arg __asm__("$4");                                                         \
        arg = v;                                                                                   \
        sample = t;                                                                                \
        /* DEBT(ORDER): Require arg, sample at this point to constrain instruction scheduling. */ \
        __asm__("" : : "r"(arg), "f"(sample));                                                     \
        if (cmp <= 0) {                                                                            \
            float (*projection)[4];                                                                \
            /* DEBT(REG): Keep row in $2 for the assignment from translation_row. */ \
            register float *row __asm__("$2");                                                     \
            func_002B5FE8(arg, curve->points, curve->tangents, curve->segments, sample);           \
            point[3] = 1.0f;                                                                       \
            model[0][0] = model[1][1] = model[2][2] = scale;                                       \
            row = translation_row;                                                                 \
            TRANSFORM_POINT(row, D_006A3970, v);                                                   \
            /* DEBT(ORDER): Keep row live across this point. */ \
            __asm__ volatile("" : "+r"(row));                                                      \
            projection = D_006A3A70;                                                               \
            VU0_ABM_MUL_MATRIX(projected, projection, model);                                      \
            shape = curve->shape;                                                                  \
            draw.color = color;                                                                    \
            func_002CD590(shape, &draw);                                                           \
        }                                                                                          \
    }

void func_01B05780(void) {
    ShapeDraw draw;
    float model[4][4], projected[4][4], point[4];
    int i;
    float *volatile translation_row;
    /* DEBT(REG): Keep v in $21 for the assignment from point. */
    register float *v __asm__("$21");
    draw.flags08 = 0;
    draw.flags = 4;
    draw.flags18 = 0;
    draw.matrix = draw.matrix1C = projected;
    func_002DD128(model);
    {
        /* DEBT(REG): Keep initial_row in $2 for the assignment to translation_row. */
        register float *initial_row __asm__("$2") = model[3];
        translation_row = initial_row;
    }
    v = point;
    /* DEBT(ORDER): Keep v live across this point. */
    __asm__("" : "+r"(v));
    for (i = 0; i < 32; i++) {
        /* DEBT(REG): Keep offset in $2 for the assignment to curve. */
        register int offset __asm__("$2") = i * sizeof(Curve);
        /* DEBT(REG): Keep base in $4 for the assignment from D_01B0F590. */
        register Curve *base __asm__("$4");
        Curve *curve;
        /* DEBT(REG): Keep loaded in $3 for the assignment from curve->shape. */
        register void *loaded __asm__("$3");
        void *shape = 0;
        base = D_01B0F590;
        curve = (Curve *)((char *)base + offset);
        loaded = curve->shape;
        if (loaded) {
            float t;
            float scale, step;
            float accel;
            u32 color, fade;
            /* DEBT(REG): Keep samples in $17 for the update samples = curve->samples. */
            register int samples __asm__("$17");
            float spacing;
            t = (float)curve->frame / (float)curve->duration;
            scale = curve->scale;
            step = curve->scaleStep;
            accel = curve->scaleAccel;
            samples = curve->samples;
            color = curve->color;
            fade = curve->colorStep;
            if (!curve->mode) {
                spacing = 1.0f / (samples * curve->duration);
                do {
                    DRAW_POINT(0.9999999999);
                    t -= spacing;
                    samples--;
                    if (func_002EC198(t, 0.0) < 0)
                        break;
                    if (!samples) {
                        color -= fade;
                        samples = curve->samples;
                        if (!(color & 0xFF000000))
                            break;
                        if (step < 0.0f) {
                            scale += step;
                            if (func_002EC198(scale, 0.0) <= 0)
                                break;
                            step += accel;
                        }
                    }
                } while (1);
            } else {
                spacing = curve->spacing;
                /* DEBT(ORDER): Require spacing at this point to constrain instruction scheduling. */
                __asm__("" : : "f"(spacing));
                goto first;
                do {
                    if (!(color & 0xFF000000))
                        break;
                    scale += step;
                    step += accel;
                first:
                    DRAW_POINT(0.9999999999);
                    t -= spacing;
                    color -= fade;
                } while (func_002EC198(t, 0.0) >= 0);
            }
            curve->shape = shape;
        }
    }
}
