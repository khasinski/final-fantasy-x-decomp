#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 g_low_backflip_scenes[];

extern void effect_target_get_pos(s32, void *, s32);
extern void energy_rain_find_closest_target(void);
extern void energy_rain_plan_approach(void);
extern void energy_rain_plan_vault(void);
extern void energy_rain_plan_backflip(void);

void energy_rain_precompute_cam_buf(void) {
    u8 *base = g_work_mem;
    u8 *s;
    s32 id;
    s32 *p;
    s32 res;
    s32 idx;

    s = base + 0x1C0000;
    g_scene_work = s;
    effect_target_get_pos(-1, s + 0xF70, 0);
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
    *(s32 *)(s + 0x54C4) = res;
    energy_rain_find_closest_target();
    energy_rain_plan_approach();
    energy_rain_plan_vault();
    energy_rain_plan_backflip();
    MsEffectSetCameraBuf(0, effect_target_get_chr_id(*(s32 *)(s + 0x54A4)));
    MsEffectSetCameraBuf(1, *(s32 *)(s + 0x54A8));
    MsEffectSetCameraBuf(2, *(s32 *)(s + 0x54B0));
    MsEffectSetCameraBuf(3, *(s32 *)(s + 0x54B4));
}
