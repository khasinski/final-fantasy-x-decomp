#include "shape_draw.h"
#include "transform_point.h"
#include "vu0.h"

#include "ovl_resident.h"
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
extern float g_pppCameraMatrix[4][4], g_pppScreenMatrix[4][4];
extern void op_spline_xyz(void *, void *, void *, int, float);
extern int func_002EC198(double, double);
extern void *op_shape_draw(void *, ShapeDraw *);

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
        __asm__("");                                                     \
        if (cmp <= 0) {                                                                            \
            float (*projection)[4];                                                                \
            float *row;                                                     \
            op_spline_xyz(arg, curve->points, curve->tangents, curve->segments, sample);           \
            point[3] = 1.0f;                                                                       \
            model[0][0] = model[1][1] = model[2][2] = scale;                                       \
            row = translation_row;                                                                 \
            TRANSFORM_POINT(row, g_pppCameraMatrix, v);                                                   \
            projection = g_pppScreenMatrix;                                                               \
            VU0_ABM_MUL_MATRIX(projected, projection, model);                                      \
            shape = curve->shape;                                                                  \
            draw.color = color;                                                                    \
            op_shape_draw(shape, &draw);                                                           \
        }                                                                                          \
    }

void scene_curve_pool_draw(void) {
    ShapeDraw draw;
    float model[4][4], projected[4][4], point[4];
    int i;
    float *translation_row;
    float *v;
    draw.flags08 = 0;
    draw.flags = 4;
    draw.flags18 = 0;
    draw.matrix = draw.matrix1C = projected;
    sceVu0UnitMatrix(model);
    {
        float *initial_row = model[3];
        translation_row = initial_row;
    }
    v = point;
    for (i = 0; i < 32; i++) {
        int offset = i * sizeof(Curve);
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
            int samples;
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
                do {
                    DRAW_POINT(0.9999999999);
                    t -= spacing;
                    color -= fade;
                    if (func_002EC198(t, 0.0) < 0)
                        break;
                    if (!(color & 0xFF000000))
                        break;
                    scale += step;
                    step += accel;
                } while (1);
            }
            curve->shape = shape;
        }
    }
}
