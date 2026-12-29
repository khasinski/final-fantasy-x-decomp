#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

extern void op_et_sword_attribute_origin_on(void);
extern s32 particle_mgr_update(void *, void *);

void blitz_ace_particle_task(P8Task *task)
{
    BlitzAceWork *w = g_scene_work;
    s32 r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    } else {
        r = 0;
    }
    if (r == 1 && w->finished == 1) {
        Ch_SetHideEffect(effect_target_get_weapon_handle(-1, 0), 0);
        op_et_sword_attribute_origin_on();
        MsEffectTerminate(g_effect_id);
    }
}
