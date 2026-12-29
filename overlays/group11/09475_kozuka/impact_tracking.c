#include "knife_attachment.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern u8 g_effect_oef2_data[];
extern void effect_target_get_root_mtx(s32, float (*)[4]);
extern void effect_vibrate_stream_play(void *, s32, s32);

void kozuka_impact_track_cb(P8PObj *actor) {
    float base[4][4], transform[4][4], center[4];
    Selected *item = &g_scene->selected[actor->param.index];
    effect_target_get_root_mtx(0, base);
    sceVu0MulMatrix(transform, base, *item->matrix);
    VU0_ADD_XYZ(center, *item->points[0], *item->points[1]);
    VU0_ADD_XYZ_INPLACE(center, *item->points[2]);
    {
        float count = 3.0f;
        VU0_DIV_XYZ_INPLACE(center, count);
    }
    sceVu0ApplyMatrix(actor->trans.f, transform, center);
    actor->trans.f[3] = 1.0f;
    effect_vibrate_stream_play(g_effect_oef2_data, 0, 1);
    actor->on_tick = 0;
}
