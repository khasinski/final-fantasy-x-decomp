#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

struct Oef2Texture;
extern void *g_effect_oef2;
extern struct Oef2Texture *g_bubble_shape_anim;
extern void *g_anim_particle_bufs;
extern u8 g_bubble_pool;
extern char g_msg_s1_bubble_init[];

extern int effect_debug_log(char *, ...);

int ss_liki_bubble_init(void)
{
    effect_debug_log(g_msg_s1_bubble_init);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    anim_particle_pool_init(&g_bubble_pool, g_anim_particle_bufs, 100);
    anim_particle_pool_set_forces(&g_bubble_pool, 0, 0.0f, 0.0f);
    return 1;
}
