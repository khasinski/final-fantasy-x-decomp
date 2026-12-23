#include "common.h"

#include "ovl_resident.h"
extern float D_01B0079C;
extern float D_01B007A8;
extern float D_01B007B4;
extern float D_01B009C0[4];
extern float D_01B009E0[4];
extern s32 D_01B00A30;
extern s32 D_01B00A38;
extern float D_01B00A70[4];

extern s32 effect_chr_get_team_side(s32);
extern float doom_get_target_thickness(s32);
extern void MsGetMapCenter(void *);
extern void mtx_look_at(void *, void *, void *);

#define SHARED_FN doom_compute_anchor_pos
#define SHARED_S1 effect_chr_get_team_side
#define SHARED_S2 D_01B00A30
#define SHARED_S3 D_01B00A38
#define SHARED_S4 doom_get_target_thickness
#include "shared/func_01B01038_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void doom_build_reaper_mtx(void *s3) {
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    s32 r[2];
    float vB0[4];
    float vC0[4];

    sceVu0UnitMatrix(s3);
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m0);
    r[0] = effect_chr_get_team_side(D_01B00A30);
    r[1] = effect_chr_get_team_side(D_01B00A38);
    if (r[0] == 1 && r[1] == 1) {
        sceVu0CopyVector(vB0, D_01B00A70);
        vB0[1] = D_01B009C0[1];
        mtx_look_at(m1, vB0, D_01B009C0);
    } else if (r[0] == 0 && r[1] == 0) {
        sceVu0CopyVector(vC0, D_01B00A70);
        vC0[1] = D_01B009C0[1];
        mtx_look_at(m1, vC0, D_01B009C0);
    } else {
        MsGetChrPos(D_01B00A38, v80);
        MsGetChrPos(D_01B00A30, v90);
        mtx_look_at(m1, v80, v90);
    }
    sceVu0MulMatrix(s3, m1, s3);
    sceVu0TransMatrix(s3, s3, D_01B009C0);
    m0[0] = D_01B009E0[0] * 0.001f;
    m0[5] = D_01B009E0[1] * 0.001f;
    m0[10] = D_01B009E0[2] * 0.001f;
    sceVu0MulMatrix(s3, s3, m0);
}
