#include "scene_objects.h"
#include "shared/battle/resident_api.h"

/* Starts a shape on the spline through `count` points, from the last one to the first if `reverse` is set. */
void scene_curve_init(SceneCurve *curve, float (*points)[4], int count, int duration, int mode, int reverse,
                      ShapeAnimation *shape, float scale, float scaleStep, float scaleAccel, u32 color, u32 colorStep,
                      int samples)
{
    int i;

    curve->shape = (u8 *)shape + shape->frames[0].offset;
    curve->mode = mode;
    curve->duration = duration;
    curve->samples = samples;
    curve->scale = scale;
    curve->scaleStep = scaleStep;
    curve->scaleAccel = scaleAccel;
    curve->spacing = 0.005f;
    curve->color = color;
    curve->colorStep = colorStep;
    curve->segments = count;
    curve->frame = 0;

    count--;
    i = count;
    do {
        if (reverse == 0) {
            *(u_long128 *)curve->points[i] = *(u_long128 *)points[i];
        } else {
            *(u_long128 *)curve->points[i] = *(u_long128 *)points[count - i];
        }
        i--;
    } while (i != -1);

    op_spline_xyz_table(curve->tangents[0], curve->points[0], count + 1);
}
