/* 09320 helper stub (20 B, 09320 @ 0x01B00C00). */

#include "common.h"

extern void effect_target_get_bone_pos(int, int, int, void *);

void sonic_tail_attach_bone77_cb(u8 *a0)
{
    effect_target_get_bone_pos(-1, 0x77, 0, a0 + 0xD0);
}
