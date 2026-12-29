#include "common.h"
#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"

struct Oef2Texture;
extern void *g_effect_oef2;
extern struct Oef2Texture *g_bubble_shape_anim;
extern void *g_bubble_particles;
extern u8 g_bubble_pool;
extern char g_msg_s0_tida_bubble_init[];

extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_set_forces(void *pool, float gravity, float drag, float *matrix);

int geosgano_escape_tidus_bubble_init(void)
{
    effect_debug_log(g_msg_s0_tida_bubble_init);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 2);
    anim_particle_pool_init(&g_bubble_pool, g_bubble_particles, 500);
    anim_particle_pool_set_forces(&g_bubble_pool, 0.0f, 0.0f, 0);
    return 1;
}
