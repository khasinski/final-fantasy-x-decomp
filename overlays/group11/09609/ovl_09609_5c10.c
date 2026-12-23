#include "p8_particle_setup.h"
#include "common.h"

struct Oef2Hdr;
extern struct Oef2Hdr g_tex_se_oef2_data;

extern void op_oef2_se_fade_out(void *, s32);

void reels_aurochs_se_fade_out(void) {
    op_oef2_se_fade_out(op_oef2_a_get(&g_tex_se_oef2_data, 6, 12), 120);
}
