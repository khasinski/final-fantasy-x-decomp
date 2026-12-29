#include "common.h"

#include "shared/battle/resident_api.h"
extern u8 g_reaper_pos[];
extern u8 g_target_optpos16[];

extern void mtx_look_at(void *, void *, void *);

void death_build_reaper_mtx(float *mtx, float *scaleVec) {
    float scale[4][4];
    float rot[4][4];

    sceVu0UnitMatrix(mtx);
    sceVu0UnitMatrix(rot);
    sceVu0UnitMatrix(scale);
    mtx_look_at(rot, g_target_optpos16, g_reaper_pos);
    sceVu0MulMatrix(mtx, rot, mtx);
    sceVu0TransMatrix(mtx, mtx, g_reaper_pos);
    scale[0][0] = scaleVec[0];
    scale[1][1] = scaleVec[1];
    scale[2][2] = scaleVec[2];
    sceVu0MulMatrix(mtx, mtx, scale);
}
