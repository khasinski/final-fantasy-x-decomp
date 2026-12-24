#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u16 h00;
    u16 h02;
    u32 w04;
    u8 pad08[0x28];
} ObjA70;

extern ObjA70 g_shape_draw_work;
extern void *g_tail_particles;
extern char g_msg_s1_tail_genko_init[];

extern void func_01B027D8(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_set_forces(void *, int, float, float);

int yu_yevon_s1_tail_genko_init(void)
{
    void **p60 = &g_tail_red_shape_anim;
    void **p64 = &g_tail_white_shape_anim;
    func_01B027D8(g_msg_s1_tail_genko_init);
    *p60 = op_oef2_a_get(g_effect_oef2, 4, 0);
    *p64 = op_oef2_a_get(g_effect_oef2, 4, 1);
    memset(&g_shape_draw_work, 0, 0x30);
    {
        u32 col = 0x80808080;
        g_shape_draw_work.w04 = col;
        g_shape_draw_work.h02 = 0x80;
    }
    anim_particle_pool_init(g_tail_particle_pool, g_tail_particles, 500);
    anim_particle_pool_set_forces(g_tail_particle_pool, 0, 0.0f, 0.0f);
    return 1;
}
