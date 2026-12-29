/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B012D8..0x01B01344, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B012D8..0x01B01344 (2 functions)
 */
#include "hellbiter_scene.h"
#include "shared/battle/effect_api.h"

extern HellbiterWork *g_scene_work;


void hellbiter_snap_par_to_head_cb(P8PObj *particle)
{
    HellbiterWork *w = g_scene_work;
    float *cy = &w->casterPos.v.y;
    float *ty = &particle->trans.v.y;

    effect_target_get_bone_pos(particle->param.chr, 0x10, 0, particle->trans.f);
    particle->on_tick = 0;
    *ty = *cy - 0.5f;
}

void hellbiter_trigger_hit_motion_cb(P8PObj *particle)
{
    effect_target_set_damage_motion(particle->param.chr, 0xE);
}
