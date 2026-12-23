#include "common.h"

#include "ovl_resident.h"
extern u8 g_debug_line_screen_mtx[];

extern void sceVu0DivVectorXYZ(float *, float *, float);
extern void sceVu0FTOI4Vector(int *, float *);
extern void effect_debug_emit_line_xyz(int, int, int, int, int, int, unsigned long);

int effect_debug_line_draw_clip(float *a0, float *a1, unsigned long a2)
{
    float v0[4];
    float v1[4];
    float p0[4];
    float p1[4];
    float s0[4];
    float s1[4];
    int i0[4];
    int i1[4];
    float d0_vec[4];
    float d1_vec[4];
    int c1 = 0;
    int c0 = 0;

    sceVu0CopyVector(v0, a0);
    sceVu0CopyVector(v1, a1);
    v0[3] = 1.0f;
    v1[3] = 1.0f;
    sceVu0ApplyMatrix(p0, g_debug_line_screen_mtx, v0);
    sceVu0ApplyMatrix(p1, g_debug_line_screen_mtx, v1);
    sceVu0DivVectorXYZ(s0, p0, p0[3]);
    sceVu0DivVectorXYZ(s1, p1, p1[3]);
    if (s0[2] > 1048562.5f) {
        c0 = 1;
    }
    if (s1[2] > 1048562.5f) {
        c1 = 1;
    }
    if (s0[3] < 0.0f) {
        c0 = 1;
    }
    if (s1[3] < 0.0f) {
        c1 = 1;
    }
    if (c0 == 0 && c1 == 0) {
    } else if (c0 != 0 && c1 != 0) {
        return 0;
    } else if (c0 == 0 && c1 != 0) {
        float d1 = p1[2] - p1[3];
        float d0 = p0[2] - p0[3];
        double t = (double)(d0 / (d1 - d0));
        float ft;
        if (t < 0.0) {
            t = 0.0 - t;
        }
        ft = (float)t;
        sceVu0SubVector(d0_vec, p1, p0);
        sceVu0ScaleVector(d0_vec, d0_vec, ft);
        sceVu0AddVector(p1, d0_vec, p0);
    } else {
        float d0 = p0[2] - p0[3];
        float d1 = p1[2] - p1[3];
        double t = (double)(d1 / (d0 - d1));
        float ft;
        if (t < 0.0) {
            t = 0.0 - t;
        }
        ft = (float)t;
        sceVu0SubVector(d1_vec, p0, p1);
        sceVu0ScaleVector(d1_vec, d1_vec, ft);
        sceVu0AddVector(p0, d1_vec, p1);
    }
    sceVu0DivVectorXYZ(s0, p0, p0[3]);
    sceVu0DivVectorXYZ(s1, p1, p1[3]);
    sceVu0FTOI4Vector(i0, s0);
    sceVu0FTOI4Vector(i1, s1);
    effect_debug_emit_line_xyz(i1[0], i1[1], i1[2], i0[0], i0[1], i0[2], a2);
    return 1;
}
