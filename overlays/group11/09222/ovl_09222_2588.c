#include "common.h"

#include "ovl_msg_types.h"
#include "externs.h"
extern u8 g_seed_shot[];
extern u16 g_scene_state;
extern float g_state_time_sec;

extern void MsEffectEndMotion(s32, s32);
extern int MsEffectSetMotionAlias(s32, s32);
extern s32 MsTestCheckMotion(s32);
extern void seed_cannon_shot_start(void *);

void seed_cannon_scene_task(Arg4 *ctx)
{
    switch (g_scene_state) {
    case 0:
        MsEffectSetMotionAlias(g_caster_id, 0xB2);
        g_state_time_sec = 0.0f;
        g_scene_state = 2;
        break;
    case 2:
        g_state_time_sec += (1.0f / 30.0f);
        if (g_state_time_sec >= 0.85f) {
            seed_cannon_shot_start(g_seed_shot);
            g_scene_state = 3;
        }
        break;
    case 3:
        if (MsTestCheckMotion(g_caster_id) != 0) {
            Arg4 arg;
            MsEffectEndMotion(g_caster_id, 0);
            arg.p00 = ctx->p00;
            EgoListItm_unlink(&arg);
        }
        break;
    }
}
