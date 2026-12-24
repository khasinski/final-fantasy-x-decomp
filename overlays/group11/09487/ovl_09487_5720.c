#include "common.h"

#include "ovl_resident.h"
extern u8 g_debug_line_screen_mtx[];

extern void sceVu0DivVectorXYZ(float *, float *, float);
extern void sceVu0FTOI4Vector(int *, float *);
extern void effect_debug_emit_line_xyz(u32, u32, u32, u32, u32, u32, unsigned long);

int effect_debug_line_draw_clip(float *start, float *end, unsigned long rgba)
{
    float world0[4];
    float world1[4];
    float proj0[4];
    float proj1[4];
    float screen0[4];
    float screen1[4];
    int i0[4];
    int i1[4];
    float d0_vec[4];
    float d1_vec[4];
    int clipped1 = 0;
    int clipped0 = 0;

    sceVu0CopyVector(world0, start);
    sceVu0CopyVector(world1, end);
    world0[3] = 1.0f;
    world1[3] = 1.0f;
    sceVu0ApplyMatrix(proj0, g_debug_line_screen_mtx, world0);
    sceVu0ApplyMatrix(proj1, g_debug_line_screen_mtx, world1);
    sceVu0DivVectorXYZ(screen0, proj0, proj0[3]);
    sceVu0DivVectorXYZ(screen1, proj1, proj1[3]);
    if (screen0[2] > 1048562.5f) {
        clipped0 = 1;
    }
    if (screen1[2] > 1048562.5f) {
        clipped1 = 1;
    }
    if (screen0[3] < 0.0f) {
        clipped0 = 1;
    }
    if (screen1[3] < 0.0f) {
        clipped1 = 1;
    }
    if (clipped0 == 0 && clipped1 == 0) {
    } else if (clipped0 != 0 && clipped1 != 0) {
        return 0;
    } else if (clipped0 == 0 && clipped1 != 0) {
        float d1 = proj1[2] - proj1[3];
        float d0 = proj0[2] - proj0[3];
        double t = (double)(d0 / (d1 - d0));
        float ft;
        if (t < 0.0) {
            t = 0.0 - t;
        }
        ft = (float)t;
        sceVu0SubVector(d0_vec, proj1, proj0);
        sceVu0ScaleVector(d0_vec, d0_vec, ft);
        sceVu0AddVector(proj1, d0_vec, proj0);
    } else {
        float d0 = proj0[2] - proj0[3];
        float d1 = proj1[2] - proj1[3];
        double t = (double)(d1 / (d0 - d1));
        float ft;
        if (t < 0.0) {
            t = 0.0 - t;
        }
        ft = (float)t;
        sceVu0SubVector(d1_vec, proj0, proj1);
        sceVu0ScaleVector(d1_vec, d1_vec, ft);
        sceVu0AddVector(proj0, d1_vec, proj1);
    }
    sceVu0DivVectorXYZ(screen0, proj0, proj0[3]);
    sceVu0DivVectorXYZ(screen1, proj1, proj1[3]);
    sceVu0FTOI4Vector(i0, screen0);
    sceVu0FTOI4Vector(i1, screen1);
    effect_debug_emit_line_xyz(i1[0], i1[1], i1[2], i0[0], i0[1], i0[2], rgba);
    return 1;
}
