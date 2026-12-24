#include "common.h"
#include "externs.h"

extern int MsEffectSetMotionAlias(s32, s32);
extern s32 MsTestCheckMotion(s32);
extern void seed_burst_volley_start(void *);
extern void MsEffectEndMotion(s32, s32);

extern u16 g_scene_state;
extern float g_state_time_sec;
extern u8 g_seed_volley[];

void seed_burst_scene_task(void **a0) {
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
                void *p;
                MsEffectEndMotion(g_caster_id, 0);
                p = *a0;
                EgoListItm_unlink(&p);
            }
            break;
    }
}
