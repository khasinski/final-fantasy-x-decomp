#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

struct Oef2Texture;
extern void *g_effect_oef2;
extern struct Oef2Texture *g_smoke_shape_anim;
extern void *g_smoke_particle_buf;
extern u8 g_smoke_pool;
extern char g_msg_s1_smoke_init[];

extern int effect_debug_log(char *, ...);

int ss_liki_smoke_init(void)
{
    effect_debug_log(g_msg_s1_smoke_init);
    g_smoke_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 1);
    anim_particle_pool_init(&g_smoke_pool, g_smoke_particle_buf, 100);
    anim_particle_pool_set_forces(&g_smoke_pool, 0, 0.0f, 0.0f);
    return 1;
}
