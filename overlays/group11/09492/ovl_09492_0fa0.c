#include "common.h"
#include "target_geometry.h"

extern void effect_get_map_center(float *);
extern double sqrt(double);

/* Intersects the line from `start` to `end` with the circle of the arena, in the XZ plane. Gives the point
 * that lies in the direction of `end`, and returns the number of points. */
int slice_dice_uw_intersect_arena(float *out, float *start, float *end)
{
    float center[4];
    float a, b, c;
    float lengthSq;
    float ac, bc;
    float discX, discZ;
    float x1, z1;
    float x2, z2;
    float dx, dz;
    double absA, absB;

    effect_get_map_center(center);
    a = end[2] - start[2];
    b = start[0] - end[0];
    c = end[0] * start[2] - start[0] * end[2];
    c += a * center[0] + b * center[2];
    lengthSq = a * a + b * b;
    ac = a * c;
    bc = b * c;
    discX = ac * ac - lengthSq * (c * c - b * b * 100.0f * 100.0f);
    discZ = bc * bc - lengthSq * (c * c - a * a * 100.0f * 100.0f);
    if (discX < 0.0f || discZ < 0.0f) {
        return 0;
    }

    absB = b;
    if (absB < 0.0) {
        absB = -absB;
    }
    absA = a;
    if (absA < 0.0) {
        absA = -absA;
    }
    if (absB >= absA) {
        x1 = (-ac + sqrt(discX)) / lengthSq;
        z1 = -(a * x1 + c) / b;
        x2 = (-ac - sqrt(discX)) / lengthSq;
        z2 = -(a * x2 + c) / b;
    } else {
        z1 = (-bc + sqrt(discZ)) / lengthSq;
        x1 = -(b * z1 + c) / a;
        z2 = (-bc - sqrt(discZ)) / lengthSq;
        x2 = -(b * z2 + c) / a;
    }

    x1 += center[0];
    x2 += center[0];
    z1 += center[2];
    z2 += center[2];
    out[0] = x1;
    out[1] = 0.0f;
    out[2] = z1;
    out[3] = 1.0f;
    dx = end[0] - start[0];
    dz = end[2] - start[2];
    if (dx * (x1 - start[0]) >= 0.0f && dz * (z1 - start[2]) >= 0.0f) {
        out[0] = x1;
        out[2] = z1;
    } else {
        out[0] = x2;
        out[2] = z2;
    }

    if (discX == 0.0f && discZ == 0.0f) {
        return 1;
    }
    return 2;
}
