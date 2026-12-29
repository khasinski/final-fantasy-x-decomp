#include "common.h"
#include "shared/battle/resident_api.h"
#include "particle_resources.h"
#include "ffx/oef2.h"

extern void *g_effect_oef2;
extern AnimatedParticle *g_anim_particle_bufs[2];
extern AnimatedParticlePool g_smoke_pool;
extern char g_msg_s1_smoke_init[];

int ss_liki_smoke_init(void)
{
    effect_debug_log(g_msg_s1_smoke_init);
    g_smoke_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 1);
    anim_particle_pool_init(&g_smoke_pool, g_anim_particle_bufs[1], 100);
    anim_particle_pool_set_forces(&g_smoke_pool, 0.0f, 0.0f, 0);
    return 1;
}
