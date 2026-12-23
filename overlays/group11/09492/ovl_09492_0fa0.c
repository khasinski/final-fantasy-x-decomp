#include "common.h"
#include "target_geometry.h"

extern void effect_get_map_center(float *);
extern double sqrt(double);

int slice_dice_uw_intersect_arena(float *out, float *start, float *end)
{
    float center[4];
    float a, b, c;
    float ab2;
    float ac, bc;
    float disc1, disc2;
    /* DEBT(REG): Keep the first X root in f22 across the second square root. */
    register float x1 __asm__("$f22");
    /* DEBT(REG): Keep the first Z root in f21 across the second square root. */
    register float z1 __asm__("$f21");
    float x2;
    float z2;
    double db, da;

    effect_get_map_center(center);
    a = end[2] - start[2];
    b = start[0] - end[0];
    c = end[0] * start[2] - start[0] * end[2];
    c += a * center[0] + b * center[2];
    ab2 = a * a + b * b;
    ac = a * c;
    bc = b * c;
    disc1 = ac * ac - ab2 * (c * c - b * b * 100.0f * 100.0f);
    disc2 = bc * bc - ab2 * (c * c - a * a * 100.0f * 100.0f);
    if (disc1 < 0.0f || disc2 < 0.0f) {
        return 0;
    }

    db = (double)b;
    if (db < 0.0) {
        db = -db;
    }
    da = (double)a;
    if (da < 0.0) {
        da = -da;
    }

    if (db >= da) {
        float neg_ac = -ac;
        float t;
        x1 = (float)(((double)neg_ac + sqrt((double)disc1)) / (double)ab2);
        t = -(a * x1 + c);
        z1 = t / b;
        x2 = (float)(((double)neg_ac - sqrt((double)disc1)) / (double)ab2);
        t = -(a * x2 + c);
        z2 = t / b;
    } else {
        float neg_bc = -bc;
        float t;
        z1 = (float)(((double)neg_bc + sqrt((double)disc2)) / (double)ab2);
        t = -(b * z1 + c);
        x1 = t / a;
        z2 = (float)(((double)neg_bc - sqrt((double)disc2)) / (double)ab2);
        t = -(b * z2 + c);
        x2 = t / a;
    }

    {
        /* DEBT(REG): Reuse the center X coordinate in f1 for both roots. */
        register float cx __asm__("$f1") = center[0];
        float cz = center[2];
        x1 += cx;
        z1 += cz;
        z2 += cz;
        x2 += cx;
    }

    out[0] = x1;
    out[1] = 0.0f;
    out[2] = z1;
    out[3] = 1.0f;

    {
        float f6 = out[1];
        /* DEBT(REG): Hold the starting X coordinate in f2 for both differences. */
        register float f2 __asm__("$f2") = start[0];
        float f0 = end[0];
        /* DEBT(REG): Keep the X displacement in f3 until the direction test. */
        register float f3 __asm__("$f3") = x1 - f2;
        float f5 = start[2];
        float f1;
        f0 = f0 - f2;
        f1 = end[2];
        f0 = f0 * f3;
        f1 = f1 - f5;
        if (f0 >= f6) {
            f0 = z1 - f5;
            if (f1 * f0 >= f6) {
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        /* DEBT(ORDER): Replace the Z coordinate before X for the second root. */
        *(volatile float *)&out[2] = z2;
        *(volatile float *)&out[0] = x2;
    done:
        ;
    }

    if (disc1 == 0.0f && disc2 == 0.0f) {
        return 1;
    }
    return 2;
}
