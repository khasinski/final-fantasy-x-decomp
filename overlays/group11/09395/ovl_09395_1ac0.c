#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ffx/oef2.h"
#include "p8_api.h"

extern void *g_wisp_particles[]; /* filled as a table of resources, see ovl_09395_31d8.c */
extern u8 g_wisp_pool[];

void mega_death_wisp_pool_init(void)
{
    g_wisp_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(g_wisp_draw_work, 0, 0x30);
    *(s16 *)(g_wisp_draw_work + 2) = 0x80;
    anim_particle_pool_init(g_wisp_pool, g_wisp_particles[0], 1000);
    anim_particle_pool_set_forces(g_wisp_pool, 0.0f, 0.0f, 0);
}
