/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B012D8..0x01B01344, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B012D8..0x01B01344 (2 functions)
 */
#include "common.h"

typedef struct Work09393_09393_12d8 {
    u8 pad0000[0x1A20];
    float unk1A20[4];
} Work09393_09393_12d8;

extern Work09393_09393_12d8 *g_scene_work;

void effect_target_get_bone_pos(int a0, int a1, int a2, void *a3);
void effect_target_set_damage_motion(int a0, int a1);

void hellbiter_snap_par_to_head_cb(u8 *a0)
{
    Work09393_09393_12d8 *w = g_scene_work;

    effect_target_get_bone_pos(*(int *)(a0 + 0x120), 0x10, 0, a0 + 0xD0);
    *(int *)(a0 + 0x104) = 0;
    *(float *)(a0 + 0xD4) = w->unk1A20[1] - 0.5f;
}

void hellbiter_trigger_hit_motion_cb(u8 *a0)
{
    effect_target_set_damage_motion(*(int *)(a0 + 0x120), 0xE);
}
