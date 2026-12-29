/* 09320 helper stub (20 B, 09320 @ 0x01B00C00). */

#include "common.h"
#include "shared/battle/effect_api.h"

void sonic_tail_attach_bone77_cb(P8PObj *particle)
{
    effect_target_get_bone_pos(-1, 0x77, 0, particle->trans.f);
}
