#include "common.h"
#include "ovl_resident.h"

extern u8 D_01B0DF58;

extern void func_01B09338(void *, s32);

void func_01B06980(void) {
    Sg_SetPause(0);
    func_01B09338(&D_01B0DF58, 0);
}
