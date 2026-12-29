#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_scale_globals.h"
#include "ffx/oef2.h"
#include "shared/battle/effect_api.h"

#ifdef FFX_EFFECT_JP
extern void *g_wisp_particles;
#else
extern void *g_wisp_particles[]; /* filled as a table of resources, see effect_init.c */
#endif
extern u8 g_wisp_pool[];

void mega_death_wisp_pool_init(void)
{
    g_wisp_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(g_wisp_draw_work, 0, 0x30);
    *(s16 *)(g_wisp_draw_work + 2) = 0x80;
#ifdef FFX_EFFECT_JP
    anim_particle_pool_init(g_wisp_pool, g_wisp_particles, 1000);
#else
    anim_particle_pool_init(g_wisp_pool, g_wisp_particles[0], 1000);
#endif
    anim_particle_pool_set_forces(g_wisp_pool, 0.0f, 0.0f, 0);
}
