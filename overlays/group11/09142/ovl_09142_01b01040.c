#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern float D_01B00820;
extern float D_01B00824;
extern int D_01B00AB8;
extern int D_01B00B34;
extern float D_01B00C00[4];
extern float D_01B00C10[4];
extern float D_01B00C20[4];
extern float D_01B00C30[4];
extern float D_01B00C40;

extern float sceVu0InnerProduct(void *, void *);
extern double atan(double);
extern double sqrt(double);
extern double dpadd(double, double);

extern float death_get_target_thickness(int);
extern void mtx_flatten_yaw_copy_pos(void *, void *);

extern int abs(int);

void death_compute_cardinal_offsets(u8 *a0)
{
    float v[4];
    float mat[4][4];
    float u0[4];
    float u1[4];
    float d;
    float f;

    mtx_flatten_yaw_copy_pos(mat, a0);

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = -D_01B00820;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(D_01B00C00, mat, v);
    func_01B04150(D_01B00C00, 5.0f);

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = D_01B00820;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(D_01B00C10, mat, v);
    func_01B04150(D_01B00C10, 5.0f);

    v[0] = -D_01B00820;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(D_01B00C20, mat, v);
    func_01B04150(D_01B00C20, 5.0f);

    v[0] = D_01B00820;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(D_01B00C30, mat, v);
    func_01B04150(D_01B00C30, 5.0f);

    sceVu0Normalize(u0, a0 + 0x20);
    sceVu0Normalize(u1, mat[2]);
    d = sceVu0InnerProduct(u0, u1);
    f = (float)atan((double)d / sqrt((double)(1.0f - d * d)));
    f = (float)dpadd(1.57079632679489665, (double)f);
    D_01B00C40 = (float)((double)(f * 180.0f) / 3.1415926535897933);
    func_01B04148(mat, 20.0f);
}

void death_compute_target_front_pos(float *a0, void *a1)
{
    float mat[4][4];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float r;
    int dy;

    Ch_GetRootGlobalMatrix(a1, mat);
    sceVu0CopyVector(v40, mat[3]);
    sceVu0CopyVector(v50, mat[2]);
    sceVu0Normalize(v50, v50);
    sceVu0ScaleVectorXYZ(v50, v50, -1.0f);
    r = death_get_target_thickness(D_01B00B34);
    Ch_GetFixHeight(a1);
    Ch_OptposGet(a1, 16, v60);
    sceVu0ScaleVectorXYZ(v70, v50, (float)((double)(r + 6.0f) - 6.0));
    sceVu0AddVector(a0, v60, v70);

    dy = abs((int)(v60[1] - v40[1]));
    if ((float)dy < 19.200001f) {
        a0[1] = v40[1] - 19.200001f;
    } else {
        a0[1] -= 8.0f;
    }
}

void death_compute_caster_to_target_pos(float *a0, void *a1)
{
    float mat[4][4];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float v80[4];
    float v90[4];
    float r;
    int dy;

    Ch_GetRootGlobalMatrix(a1, mat);
    sceVu0CopyVector(v40, mat[3]);
    MsGetChrPos(D_01B00B34, v80);
    MsGetChrPos(D_01B00AB8, v90);
    sceVu0SubVector(v50, v90, v80);
    sceVu0Normalize(v50, v50);
    r = death_get_target_thickness(D_01B00B34) + D_01B00824;
    Ch_GetFixHeight(a1);
    Ch_OptposGet(a1, 16, v60);
    sceVu0ScaleVectorXYZ(v70, v50, (float)((double)(r + 6.0f) - 6.0));
    sceVu0AddVector(a0, v60, v70);

    dy = abs((int)(v60[1] - v40[1]));
    if ((float)dy < 19.200001f) {
        a0[1] = v40[1] - 19.200001f;
    } else {
        a0[1] -= 8.0f;
    }
}
