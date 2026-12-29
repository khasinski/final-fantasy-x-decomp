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
    float offset[4];
    float mat[4][4];
    float axis[4];
    float flatAxis[4];
    float d;
    float f;

    mtx_flatten_yaw_copy_pos(mat, mtx);

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = -g_camera_point_distance;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_neg_z, mat, offset);
    effect_debug_draw_point(g_camera_point_neg_z, 5.0f);

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = g_camera_point_distance;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_pos_z, mat, offset);
    effect_debug_draw_point(g_camera_point_pos_z, 5.0f);

    offset[0] = -g_camera_point_distance;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_neg_x, mat, offset);
    effect_debug_draw_point(g_camera_point_neg_x, 5.0f);

    offset[0] = g_camera_point_distance;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(g_camera_point_pos_x, mat, offset);
    effect_debug_draw_point(g_camera_point_pos_x, 5.0f);

    sceVu0Normalize(axis, mtx + 0x20);
    sceVu0Normalize(flatAxis, mat[2]);
    d = sceVu0InnerProduct(axis, flatAxis);
    f = (float)atan((double)d / sqrt((double)(1.0f - d * d)));
    f = (float)dpadd(1.57079632679489665, (double)f);
    g_reaper_tilt_supplement_deg = (float)((double)(f * 180.0f) / 3.1415926535897933);
    effect_debug_draw_matrix_axes(mat, 20.0f);
}

void death_compute_target_front_pos(float *out, void *chr)
{
    float mat[4][4];
    float rootPos[4];
    float facing[4];
    float hitPos[4];
    float distance[4];
    float r;
    int dy;

    Ch_GetRootGlobalMatrix(chr, mat);
    sceVu0CopyVector(rootPos, mat[3]);
    sceVu0CopyVector(facing, mat[2]);
    sceVu0Normalize(facing, facing);
    sceVu0ScaleVectorXYZ(facing, facing, -1.0f);
    r = death_get_target_thickness(g_target_id);
    Ch_GetFixHeight(chr);
    Ch_OptposGet(chr, 16, hitPos);
    sceVu0ScaleVectorXYZ(distance, facing, (float)((double)(r + 6.0f) - 6.0));
    sceVu0AddVector(out, hitPos, distance);

    dy = abs((int)(hitPos[1] - rootPos[1]));
    if ((float)dy < 19.200001f) {
        out[1] = rootPos[1] - 19.200001f;
    } else {
        out[1] -= 8.0f;
    }
#ifdef FFX_EFFECT_JP
    death_debug_vector("t_pos", rootPos);
    death_debug_vector("t_hitpos", hitPos);
    death_debug_vector("death pos", out);
#endif
}

void death_compute_caster_to_target_pos(float *out, void *chr)
{
    float mat[4][4];
    float rootPos[4];
    float direction[4];
    float hitPos[4];
    float distance[4];
    float targetPos[4];
    float casterPos[4];
    float r;
    int dy;

    Ch_GetRootGlobalMatrix(chr, mat);
    sceVu0CopyVector(rootPos, mat[3]);
    MsGetChrPos(g_target_id, targetPos);
    MsGetChrPos(g_caster_id, casterPos);
    sceVu0SubVector(direction, casterPos, targetPos);
    sceVu0Normalize(direction, direction);
    r = death_get_target_thickness(g_target_id) + g_target_thickness_bias;
    Ch_GetFixHeight(chr);
    Ch_OptposGet(chr, 16, hitPos);
    sceVu0ScaleVectorXYZ(distance, direction, (float)((double)(r + 6.0f) - 6.0));
    sceVu0AddVector(out, hitPos, distance);

    dy = abs((int)(hitPos[1] - rootPos[1]));
    if ((float)dy < 19.200001f) {
        out[1] = rootPos[1] - 19.200001f;
    } else {
        out[1] -= 8.0f;
    }
#ifdef FFX_EFFECT_JP
    death_debug_vector("t_pos", rootPos);
    death_debug_vector("t_hitpos", hitPos);
    death_debug_vector("death pos", out);
#endif
}
