#include "p8_particle_setup.h"
#include "common.h"

extern u8 D_01C03DD0;

extern void op_oef2_se_fade_out(void *, s32);

void func_01B05C10(void) {
    op_oef2_se_fade_out(func_002B49A0(&D_01C03DD0, 6, 12), 120);
}
