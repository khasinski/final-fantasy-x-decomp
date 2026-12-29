#include "scene.h"
#include "shared/battle/resident_api.h"
#include "effect_runtime.h"

extern u16 g_scene_state;
extern float g_scene_time_sec;

extern void MsEffectEndMotion(s32, s32);
extern s32 MsTestCheckMotion(s32);

void ronso_seed_cannon_scene_task(EgoTaskCall *call)
{
    switch (g_scene_state) {
    case 0:
        g_scene_state++;
        /* fallthrough */
    case 1:
        MsEffectSetMotion(g_caster_id, 0xB8);
        g_scene_time_sec = 0.0f;
        g_scene_state = 2;
        break;
    case 2:
        if (MsTestCheckMotion(g_caster_id) != 0) {
            MsEffectSetMotion(g_caster_id, 0xB9);
            ronso_seed_cannon_shot_start(&g_seed_shot);
            g_scene_state = 3;
        }
        break;
    case 3:
        if (g_scene_time_sec >= 0.8f) {
            MsEffectSetMotion(g_caster_id, 0xBA);
            g_scene_state++;
        }
        break;
    case 4:
        if (MsTestCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(call->task);
        }
        break;
    }
    g_scene_time_sec += (1.0f / 30.0f);
}
