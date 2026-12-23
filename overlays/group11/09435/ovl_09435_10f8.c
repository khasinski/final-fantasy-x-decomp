#include "common.h"

extern void effect_get_map_center(float *);
extern double sqrt(double);

int slice_dice_intersect_arena_circle(float *out, float *p1, float *p2, float radius)
{
    float center[4];
    float a, b, c;
    float ab2;
    float ac, bc;
    float disc1, disc2;
    register float x1 __asm__("$f22"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register float z1 __asm__("$f21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float x2;
    float z2;
    double db, da;

    effect_get_map_center(center);
    a = p2[2] - p1[2];
    b = p1[0] - p2[0];
    c = p2[0] * p1[2] - p1[0] * p2[2];
    c += a * center[0] + b * center[2];
    ab2 = a * a + b * b;
    ac = a * c;
    bc = b * c;
    disc1 = ac * ac - ab2 * (c * c - b * b * radius * radius);
    disc2 = bc * bc - ab2 * (c * c - a * a * radius * radius);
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
        float cx = center[0]; /* DEBT(REG): pin to match ee-gcc register allocation */
        float cz = center[2];
        x1 += cx;
        z2 += cz;
        z1 += cz;
        x2 += cx;
    }

    out[0] = x1;
    out[1] = 0.0f;
    out[2] = z1;
    out[3] = 1.0f;

    {
        float dx = p2[0] - p1[0];
        register float rx __asm__("$f3") = x1 - p1[0]; /* DEBT(REG): pin to match ee-gcc register allocation */
        float dz = p2[2] - p1[2];
        float t = dx * rx;
        if (t >= 0.0f) {
            t = z1 - p1[2];
            if (dz * t >= 0.0f) {
                goto done; /* DEBT(GOTO): plain if condition likely original */
            }
        }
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
