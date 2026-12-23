#include "common.h"
#include "ovl_resident.h"
#include "externs.h"



s32 mega_death_target_hit_motion(s32 a0) {
    if (a0 > D_01B00F58 - 1) {
        return 1;
    }
    if (D_01B00F60[a0] == 0) {
        return 1;
    }
    MsDamageSetMotion(D_01B00F54[a0], 5, 1);
    return 1;
}
