#include "triangle_scene.h"

#include "ovl_resident.h"
extern void effect_target_get_root_mtx(s32, float (*)[4]);
extern void *effect_target_get_handle(s32);
extern s32 Ch_TextureSetImageBase(void *, s32, s32);
extern s32 Ch_TextureSetClutBase(void *, s32, s32);
extern void Ch_TextureLoadClut(void *, s32);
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

void kozuka_embedded_knives_task(SceneTask *task) {
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    float m4[4][4];
    float va[4];
    float vb[4];
    float vc[4];
    float vd[4];
    float ve[4];
    float vf[4];
    TriangleScene *scene = D_01B0A068;
    void *p;
    s32 i;

    if (scene->holdFrames > 0) {
        scene->holdFrames -= 1;
    } else if (scene->fadeFrames > 0) {
        scene->fadeFrames -= 1;
    }

    effect_target_get_root_mtx(0, m4);
    p = effect_target_get_handle(2);
    Ch_TextureSetImageBase(p, -1, 0x3C00);
    Ch_TextureSetClutBase(p, -1, 0x2EE0);
    Ch_TextureLoadImage(p, -1);
    Ch_TextureLoadClut(p, -1);

    for (i = 0; i < 3; i++) {
        Selected *it = &scene->selected[i];

        sceVu0UnitMatrix(m1);
        sceVu0RotMatrixY(m1, m1, it->rotation[2]);
        sceVu0RotMatrixX(m1, m1, -1.5707964f);
        sceVu0UnitMatrix(m0);
        sceVu0RotMatrixX(m0, m0, it->rotation[0]);
        sceVu0RotMatrixY(m0, m0, it->rotation[1]);
        sceVu0MulMatrix(m0, m0, m1);

        sceVu0MulMatrix(m2, m4, *it->matrix);
        sceVu0ApplyMatrix(va, m2, (*it->points[0]));
        sceVu0ApplyMatrix(vb, m2, (*it->points[1]));
        sceVu0ApplyMatrix(vc, m2, (*it->points[2]));
        tri_calc_normal(ve, va, vb, vc);

        ve[0] *= 1000.0f;
        ve[1] *= 1000.0f;
        ve[2] *= 1000.0f;
        vd[0] = 0.0f;
        vd[1] = 0.0f;
        vd[2] = 0.0f;
        vd[3] = 0.0f;
        vec3_dir_to_pitch_yaw(vf, vd, ve);

        vd[0] = 0.0f;
        vd[1] = -6.0f;
        vd[2] = 0.0f;
        vd[3] = 1.0f;
        sceVu0ApplyMatrix(vd, m0, vd);
        m0[3][0] += vd[0];
        m0[3][1] += vd[1];
        m0[3][2] += vd[2];

        sceVu0UnitMatrix(m3);
        sceVu0RotMatrixX(m3, m3, wrap_angle(vf[0] - it->direction[0]));
        sceVu0RotMatrixY(m3, m3, wrap_angle(vf[1] - it->direction[1]));
        sceVu0MulMatrix(m0, m3, m0);

        vd[0] = ((*it->points[0])[0] + (*it->points[1])[0] + (*it->points[2])[0]) / 3.0f;
        vd[1] = ((*it->points[0])[1] + (*it->points[1])[1] + (*it->points[2])[1]) / 3.0f;
        vd[2] = ((*it->points[0])[2] + (*it->points[1])[2] + (*it->points[2])[2]) / 3.0f;
        vd[3] = 1.0f;
        sceVu0ApplyMatrix(vd, m2, vd);
        m0[3][0] += vd[0];
        m0[3][1] += vd[1];
        m0[3][2] += vd[2];
        m0[3][3] = 1.0f;

        sceVu0ScaleVectorXYZ(m0[0], m0[0], 0.002f);
        sceVu0ScaleVectorXYZ(m0[1], m0[1], 0.002f);
        sceVu0ScaleVectorXYZ(m0[2], m0[2], 0.002f);
        kozuka_draw_embedded_knife(m0);
    }
}
