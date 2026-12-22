#include "p8_particle_setup.h"
#include "common.h"

struct Oef2Hdr;
extern struct Oef2Hdr D_01C03DD0;

extern void op_oef2_se_fade_out(void *, s32);

void func_01B05C10(void) {
    op_oef2_se_fade_out(op_oef2_a_get(&D_01C03DD0, 6, 12), 120);
}
