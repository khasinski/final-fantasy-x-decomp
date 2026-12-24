#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ffx/oef2.h"

extern void *g_wisp_particles;
extern u8 g_wisp_pool[];

extern void anim_particle_pool_init(void *, void *, s32);
extern void anim_particle_pool_set_forces(void *, float gravity, float drag, float *matrix);

void mega_death_wisp_pool_init(void)
{
    void *s0;
    void *a1;

    g_wisp_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(g_wisp_draw_work, 0, 0x30);
    *(s16 *)(g_wisp_draw_work + 2) = 0x80;
    s0 = g_wisp_pool;
    a1 = g_wisp_particles;
    __asm__("" : "+r"(a1) : "r"(s0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    anim_particle_pool_init(s0, a1, 1000);
    anim_particle_pool_set_forces(s0, 0.0f, 0.0f, 0);
}
