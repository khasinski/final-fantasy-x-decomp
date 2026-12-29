#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_scene_globals.h"
extern float g_camera_point_distance;
extern float g_target_thickness_bias;
extern int g_caster_id;
extern int g_target_id;
extern float g_camera_point_neg_z[4];
extern float g_camera_point_pos_z[4];
extern float g_camera_point_neg_x[4];
extern float g_camera_point_pos_x[4];
extern float g_reaper_tilt_supplement_deg;

extern float sceVu0InnerProduct(void *, void *);
extern double atan(double);
extern double sqrt(double);
extern double dpadd(double, double);

extern float death_get_target_thickness(int);
extern void mtx_flatten_yaw_copy_pos(void *, void *);

extern int abs(int);
#ifdef FFX_EFFECT_JP
extern void death_debug_vector(char *, float *);
#endif

void death_compute_cardinal_offsets(u8 *mtx)
{
    float v[4];
    float mat[4][4];
    float u0[4];
    float u1[4];
    float d;
    float f;

    mtx_flatten_yaw_copy_pos(mat, mtx);

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = -g_camera_point_distance;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_neg_z, mat, v);
    func_01B04150(g_camera_point_neg_z, 5.0f);

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = g_camera_point_distance;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_pos_z, mat, v);
    func_01B04150(g_camera_point_pos_z, 5.0f);

    v[0] = -g_camera_point_distance;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_neg_x, mat, v);
    func_01B04150(g_camera_point_neg_x, 5.0f);

    v[0] = g_camera_point_distance;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_pos_x, mat, v);
    func_01B04150(g_camera_point_pos_x, 5.0f);

    sceVu0Normalize(u0, mtx + 0x20);
    sceVu0Normalize(u1, mat[2]);
    d = sceVu0InnerProduct(u0, u1);
    f = (float)atan((double)d / sqrt((double)(1.0f - d * d)));
    f = (float)dpadd(1.57079632679489665, (double)f);
    g_reaper_tilt_supplement_deg = (float)((double)(f * 180.0f) / 3.1415926535897933);
    func_01B04148(mat, 20.0f);
}

void death_compute_target_front_pos(float *out, void *chr)
{
    float mat[4][4];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float r;
    int dy;

    Ch_GetRootGlobalMatrix(chr, mat);
    sceVu0CopyVector(v40, mat[3]);
    sceVu0CopyVector(v50, mat[2]);
    sceVu0Normalize(v50, v50);
    sceVu0ScaleVectorXYZ(v50, v50, -1.0f);
    r = death_get_target_thickness(g_target_id);
    Ch_GetFixHeight(chr);
    Ch_OptposGet(chr, 16, v60);
    sceVu0ScaleVectorXYZ(v70, v50, (float)((double)(r + 6.0f) - 6.0));
    sceVu0AddVector(out, v60, v70);

    dy = abs((int)(v60[1] - v40[1]));
    if ((float)dy < 19.200001f) {
        out[1] = v40[1] - 19.200001f;
    } else {
        out[1] -= 8.0f;
    }
#ifdef FFX_EFFECT_JP
    death_debug_vector("t_pos", v40);
    death_debug_vector("t_hitpos", v60);
    death_debug_vector("death pos", out);
#endif
}

void death_compute_caster_to_target_pos(float *out, void *chr)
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

    Ch_GetRootGlobalMatrix(chr, mat);
    sceVu0CopyVector(v40, mat[3]);
    MsGetChrPos(g_target_id, v80);
    MsGetChrPos(g_caster_id, v90);
    sceVu0SubVector(v50, v90, v80);
    sceVu0Normalize(v50, v50);
    r = death_get_target_thickness(g_target_id) + g_target_thickness_bias;
    Ch_GetFixHeight(chr);
    Ch_OptposGet(chr, 16, v60);
    sceVu0ScaleVectorXYZ(v70, v50, (float)((double)(r + 6.0f) - 6.0));
    sceVu0AddVector(out, v60, v70);

    dy = abs((int)(v60[1] - v40[1]));
    if ((float)dy < 19.200001f) {
        out[1] = v40[1] - 19.200001f;
    } else {
        out[1] -= 8.0f;
    }
#ifdef FFX_EFFECT_JP
    death_debug_vector("t_pos", v40);
    death_debug_vector("t_hitpos", v60);
    death_debug_vector("death pos", out);
#endif
}
