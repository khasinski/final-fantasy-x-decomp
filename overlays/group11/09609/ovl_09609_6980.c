#include "common.h"
#include "ovl_resident.h"

extern u8 D_01B0DF58;

extern void effect_motion_seq_end(void *, s32);

void func_01B06980(void) {
    Sg_SetPause(0);
    effect_motion_seq_end(&D_01B0DF58, 0);
}
