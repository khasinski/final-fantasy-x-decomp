/* Effect 09223 (Seed Burst): Task that runs the scene, started by the container's init. It plays the caster's motions
 * and after 0.75 seconds starts a volley of eight seeds at the first target, one every 0.2 seconds. Normally each
 * seed shows the hit particle, the last one applies the damage and the others make the target play a hit motion. If
 * MsGetDamageResult gives 1, the first seed applies the damage and there is no hit particle. */
#include "common.h"
#include "shared/ego/task_and_control_init.h"
#include "scene_globals.h"
#include "shared/battle/resident_api.h"

extern int MsEffectSetMotionAlias(s32, s32);
extern s32 MsTestCheckMotion(s32);
extern void seed_burst_volley_start(void *);

extern u16 g_scene_state;
extern float g_state_time_sec;
extern u8 g_seed_volley[];

void seed_burst_scene_task(EgoTaskCall *call) {
    u16 next;

    switch (g_scene_state) {
        case 0:
            MsEffectSetMotionAlias(g_caster_id, 0xBA);
            next = 1;
            g_scene_state = next;
            g_state_time_sec = 0.0f;
            break;
        case 1:
            g_state_time_sec += 1.0f / 30.0f;
            if (g_state_time_sec < 0.75f) {
                break;
            }
            seed_burst_volley_start(g_seed_volley);
            g_scene_state = 2;
        case 2:
            if (MsTestCheckMotion(g_caster_id) != 0) {
                MsEffectSetMotionAlias(g_caster_id, 0xBB);
                next = 3;
                g_scene_state = next;
                g_state_time_sec = 0.0f;
            }
            break;
        case 3:
            g_state_time_sec += 1.0f / 30.0f;
            if (g_state_time_sec >= 1.4f) {
                MsEffectSetMotionAlias(g_caster_id, 0xBC);
                next = 4;
                g_scene_state = next;
            }
            break;
        case 4:
            if (MsTestCheckMotion(g_caster_id) != 0) {
                MsEffectEndMotion(g_caster_id, 0);
                ego_task_unlink(call->task);
            }
            break;
    }
}
