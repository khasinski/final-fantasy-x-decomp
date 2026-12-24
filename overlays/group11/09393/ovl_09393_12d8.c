/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B012D8..0x01B01344, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B012D8..0x01B01344 (2 functions)
 */
#include "scene.h"

extern HellbiterWork *g_scene_work;

void effect_target_get_bone_pos(int a0, int a1, int a2, void *a3);
void effect_target_set_damage_motion(int a0, int a1);

void hellbiter_snap_par_to_head_cb(P8PObj *a0)
{
    HellbiterWork *w = g_scene_work;
    float *cy = &w->casterPos.v.y;
    float *ty = &a0->trans.v.y;

    effect_target_get_bone_pos(a0->param.chr, 0x10, 0, a0->trans.f);
    a0->on_tick = 0;
    *ty = *cy - 0.5f;
}

void hellbiter_trigger_hit_motion_cb(P8PObj *a0)
{
    effect_target_set_damage_motion(a0->param.chr, 0xE);
}
