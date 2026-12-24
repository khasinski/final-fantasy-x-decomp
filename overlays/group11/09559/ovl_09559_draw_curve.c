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

extern Curve g_curve_pool[32];
extern float g_pppCameraMatrix[4][4], g_pppScreenMatrix[4][4];
extern void op_spline_xyz(float *dst, float t, void *pts, void *tbl, int n);
extern void *op_shape_draw(void *, ShapeDraw *);

/* Draw the shape at the point t of the curve, unless t is at or past the end (1.0). */
#define DRAW_POINT()                                                            \
    if (t <= 0.9999999999) {                                                    \
        op_spline_xyz(point, t, curve->points, curve->tangents, curve->segments); \
        point[3] = 1.0f;                                                        \
        model[0][0] = model[1][1] = model[2][2] = scale;                        \
        TRANSFORM_POINT(model[3], g_pppCameraMatrix, point);                    \
        VU0_ABM_MUL_MATRIX(projected, g_pppScreenMatrix, model);                \
        shape = curve->shape;                                                   \
        draw.color = color;                                                     \
        op_shape_draw(shape, &draw);                                            \
    }

void scene_curve_pool_draw(void) {
    ShapeDraw draw;
    float model[4][4], projected[4][4], point[4];
    int i;

    draw.flags08 = 0;
    draw.flags = 4;
    draw.flags18 = 0;
    draw.matrix = draw.matrix1C = projected;
    sceVu0UnitMatrix(model);
    for (i = 0; i < 32; i++) {
        Curve *curve = &g_curve_pool[i];

        if (curve->shape) {
            float t = (float)curve->frame / (float)curve->duration;
            float scale = curve->scale;
            float step = curve->scaleStep;
            float accel = curve->scaleAccel;
            int samples = curve->samples;
            u32 color = curve->color;
            u32 fade = curve->colorStep;
            float spacing;
            void *shape = 0;            /* stays 0 when no point is drawn, which frees the curve */

            if (!curve->mode) {
                spacing = 1.0f / (samples * curve->duration);
                for (;;) {
                    DRAW_POINT();
                    t -= spacing;
                    samples--;
                    if (t < 0.0) {
                        break;
                    }
                    if (!samples) {
                        color -= fade;
                        samples = curve->samples;
                        if (!(color & 0xFF000000)) {
                            break;
                        }
                        if (step < 0.0f) {
                            scale += step;
                            if (scale <= 0.0) {
                                break;
                            }
                            step += accel;
                        }
                    }
                }
            } else {
                spacing = curve->spacing;
                for (;;) {
                    DRAW_POINT();
                    t -= spacing;
                    color -= fade;
                    if (t < 0.0) {
                        break;
                    }
                    if (!(color & 0xFF000000)) {
                        break;
                    }
                    scale += step;
                    step += accel;
                }
            }
            curve->shape = shape;
        }
    }
}
