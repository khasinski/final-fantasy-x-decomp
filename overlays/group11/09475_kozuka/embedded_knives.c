#include "knife_attachment.h"

#include "shared/battle/resident_api.h"
extern void effect_target_get_root_mtx(s32, float (*)[4]);
extern void *effect_target_get_handle(s32);
extern void tri_calc_normal(float *, float *, float *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

static inline float wrap_angle(float a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

void kozuka_embedded_knives_task(P8Task *task) {
    float knife_mtx[4][4];
    float base_rot_mtx[4][4];
    float part_mtx[4][4];
    float align_mtx[4][4];
    float root_mtx[4][4];
    float corner0[4];
    float corner1[4];
    float corner2[4];
    float offset[4];
    float normal[4];
    float angles[4];
    TriangleScene *scene = g_scene;
    void *chr;
    s32 i;

    if (scene->holdFrames > 0) {
        scene->holdFrames -= 1;
    } else if (scene->fadeFrames > 0) {
        scene->fadeFrames -= 1;
    }

    effect_target_get_root_mtx(0, root_mtx);
    chr = effect_target_get_handle(2);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);

    for (i = 0; i < 3; i++) {
        Selected *hit = &scene->selected[i];

        sceVu0UnitMatrix(base_rot_mtx);
        sceVu0RotMatrixY(base_rot_mtx, base_rot_mtx, hit->rotation[2]);
        sceVu0RotMatrixX(base_rot_mtx, base_rot_mtx, -1.5707964f);
        sceVu0UnitMatrix(knife_mtx);
        sceVu0RotMatrixX(knife_mtx, knife_mtx, hit->rotation[0]);
        sceVu0RotMatrixY(knife_mtx, knife_mtx, hit->rotation[1]);
        sceVu0MulMatrix(knife_mtx, knife_mtx, base_rot_mtx);

        sceVu0MulMatrix(part_mtx, root_mtx, *hit->matrix);
        sceVu0ApplyMatrix(corner0, part_mtx, (*hit->points[0]));
        sceVu0ApplyMatrix(corner1, part_mtx, (*hit->points[1]));
        sceVu0ApplyMatrix(corner2, part_mtx, (*hit->points[2]));
        tri_calc_normal(normal, corner0, corner1, corner2);

        normal[0] *= 1000.0f;
        normal[1] *= 1000.0f;
        normal[2] *= 1000.0f;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        offset[3] = 0.0f;
        vec3_dir_to_pitch_yaw(angles, offset, normal);

        offset[0] = 0.0f;
        offset[1] = -6.0f;
        offset[2] = 0.0f;
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(offset, knife_mtx, offset);
        knife_mtx[3][0] += offset[0];
        knife_mtx[3][1] += offset[1];
        knife_mtx[3][2] += offset[2];

        sceVu0UnitMatrix(align_mtx);
        sceVu0RotMatrixX(align_mtx, align_mtx, wrap_angle(angles[0] - hit->direction[0]));
        sceVu0RotMatrixY(align_mtx, align_mtx, wrap_angle(angles[1] - hit->direction[1]));
        sceVu0MulMatrix(knife_mtx, align_mtx, knife_mtx);

        offset[0] = ((*hit->points[0])[0] + (*hit->points[1])[0] + (*hit->points[2])[0]) / 3.0f;
        offset[1] = ((*hit->points[0])[1] + (*hit->points[1])[1] + (*hit->points[2])[1]) / 3.0f;
        offset[2] = ((*hit->points[0])[2] + (*hit->points[1])[2] + (*hit->points[2])[2]) / 3.0f;
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(offset, part_mtx, offset);
        knife_mtx[3][0] += offset[0];
        knife_mtx[3][1] += offset[1];
        knife_mtx[3][2] += offset[2];
        knife_mtx[3][3] = 1.0f;

        sceVu0ScaleVectorXYZ(knife_mtx[0], knife_mtx[0], 0.002f);
        sceVu0ScaleVectorXYZ(knife_mtx[1], knife_mtx[1], 0.002f);
        sceVu0ScaleVectorXYZ(knife_mtx[2], knife_mtx[2], 0.002f);
        kozuka_draw_embedded_knife(knife_mtx);
    }
}
