#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern float D_01B009D0[4];
extern s32 D_01B00A40;
extern s32 D_01B00A48;
extern float D_01B00A80[4];

extern void mtx_look_at(void *, void *, void *);

void doom_build_reaper_mtx(void *s1) {
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    s32 team[2];

    sceVu0UnitMatrix(s1);
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m0);
    team[0] = effect_chr_get_team_side(D_01B00A40);
    team[1] = effect_chr_get_team_side(D_01B00A48);
    if (team[0] == 1 && team[1] == 1) {
        float vB0[4];
        sceVu0CopyVector(vB0, D_01B00A80);
        vB0[1] = D_01B009D0[1];
        mtx_look_at(m1, vB0, D_01B009D0);
    } else if (team[0] == 0 && team[1] == 0) {
        float vC0[4];
        sceVu0CopyVector(vC0, D_01B00A80);
        vC0[1] = D_01B009D0[1];
        mtx_look_at(m1, vC0, D_01B009D0);
    } else {
        MsGetChrPos(D_01B00A48, v80);
        MsGetChrPos(D_01B00A40, v90);
        mtx_look_at(m1, v80, v90);
    }
    sceVu0MulMatrix(s1, m1, s1);
    sceVu0TransMatrix(s1, s1, D_01B009D0);
    m0[0] = D_01B009F0[0] * 0.00100000005f;
    m0[5] = D_01B009F0[1] * 0.00100000005f;
    m0[10] = D_01B009F0[2] * 0.00100000005f;
    sceVu0MulMatrix(s1, s1, m0);
}
