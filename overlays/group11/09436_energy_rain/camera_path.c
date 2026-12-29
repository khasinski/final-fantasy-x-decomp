#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene.h"
extern s32 g_low_backflip_scenes[];

extern void energy_rain_find_closest_target(void);
extern void energy_rain_plan_approach(void);
extern void energy_rain_plan_vault(void);
extern void energy_rain_plan_backflip(void);

void energy_rain_precompute_cam_buf(void) {
    u8 *base = g_work_mem;
    EnergyRainWork *w;
    s32 id;
    s32 *p;
    s32 res;
    s32 idx;

    w = (EnergyRainWork *)(base + 0x1C0000);
    g_scene_work = w;
    effect_target_get_pos(-1, &w->origin, 0);
    id = MsGetBattleScene();
    res = -1;
    p = g_low_backflip_scenes;
    idx = 0;
    while (*p != -1) {
        if (*p == id) {
            res = idx;
            break;
        }
        p++;
        idx++;
    }
    w->lowBackflipScene = res;
    energy_rain_find_closest_target();
    energy_rain_plan_approach();
    energy_rain_plan_vault();
    energy_rain_plan_backflip();
    MsEffectSetCameraBuf(0, effect_target_get_chr_id(w->target));
    MsEffectSetCameraBuf(1, w->approachFrames);
    MsEffectSetCameraBuf(2, w->vaultFrames);
    MsEffectSetCameraBuf(3, w->backflipFrames);
}
