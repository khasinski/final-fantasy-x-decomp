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
extern void op_spline_xyz(void *dst, float t, void *points, void *tangents, int count);
extern void *op_shape_draw(void *, ShapeDraw *);

void scene_curve_pool_draw(void)
{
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
            float t, scale, step, accel;
            u32 color, fade;
            int samples;
            float spacing;
            void *shape = 0;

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
                    if (t <= 0.9999999999) {
                        op_spline_xyz(point, t, curve->points, curve->tangents, curve->segments);
                        point[3] = 1.0f;
                        model[0][0] = model[1][1] = model[2][2] = scale;
                        TRANSFORM_POINT(model[3], g_pppCameraMatrix, point);
                        VU0_ABM_MUL_MATRIX(projected, g_pppScreenMatrix, model);
                        shape = curve->shape;
                        draw.color = color;
                        op_shape_draw(shape, &draw);
                    }
                    t -= spacing;
                    samples--;
                    if (t < 0.0)
                        break;
                    if (!samples) {
                        color -= fade;
                        samples = curve->samples;
                        if (!(color & 0xFF000000))
                            break;
                        if (step < 0.0f) {
                            scale += step;
                            if (scale <= 0.0)
                                break;
                            step += accel;
                        }
                    }
                } while (1);
            } else {
                spacing = curve->spacing;
                do {
                    if (t <= 0.9999999999) {
                        op_spline_xyz(point, t, curve->points, curve->tangents, curve->segments);
                        point[3] = 1.0f;
                        model[0][0] = model[1][1] = model[2][2] = scale;
                        TRANSFORM_POINT(model[3], g_pppCameraMatrix, point);
                        VU0_ABM_MUL_MATRIX(projected, g_pppScreenMatrix, model);
                        shape = curve->shape;
                        draw.color = color;
                        op_shape_draw(shape, &draw);
                    }
                    t -= spacing;
                    color -= fade;
                    if (t < 0.0)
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
