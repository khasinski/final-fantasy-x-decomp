#include "shared/particle/particle_config.h"
#include "common.h"
#include "ffx/oef2.h"

struct Oef2Hdr;
extern struct Oef2Hdr g_tex_se_oef2_data;

extern void op_oef2_se_fade_out(void *, s32);

void reels_aurochs_se_fade_out(void) {
    op_oef2_se_fade_out(op_oef2_a_get(&g_tex_se_oef2_data, OEF2_TABLE_SOUNDS, 12), 120);
}
