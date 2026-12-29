#include "common.h"

#include "shared/battle/resident_api.h"
#include "tail_particles.h"
extern float g_tail_red_spawn_count;
extern float g_tail_white_spawn_count;
extern u8 *g_anim_particle_packet_ptr;
extern u8 g_shape_draw_work[];
extern int g_tail_active_count;
extern u8 g_spirit_path_pos[];
extern char g_msg_packet_oanm_overflow[];

extern void yu_yevon_tail_genko_spawn_red(void *, void *, void *);
extern void yu_yevon_tail_genko_spawn_white(void *, void *, void *);
extern void anim_particle_pool_update(void *);
extern int anim_particle_pool_count_active(void *);
extern u8 *anim_particle_pool_draw(void *, void *, u8 *, float);
extern void effect_debug_error(char *, ...);

int yu_yevon_s1_tail_genko_update(void)
{
    float pos[4];
    int i;

    sceVu0CopyVector(pos, g_spirit_path_pos);
    g_tail_red_spawn_count = (g_tail_red_spawn_count < 1.0f) ? 1.0f : ((g_tail_red_spawn_count > 50.0f) ? 50.0f : g_tail_red_spawn_count);
    g_tail_white_spawn_count = (g_tail_white_spawn_count < 1.0f) ? 1.0f : ((g_tail_white_spawn_count > 50.0f) ? 50.0f : g_tail_white_spawn_count);

    for (i = 0; i < (int)g_tail_red_spawn_count; i++) {
        yu_yevon_tail_genko_spawn_red(g_tail_particle_pool, g_tail_red_shape_anim, pos);
    }
    for (i = 0; i < (int)g_tail_white_spawn_count; i++) {
        yu_yevon_tail_genko_spawn_white(g_tail_particle_pool, g_tail_white_shape_anim, pos);
    }
    anim_particle_pool_update(g_tail_particle_pool);
    g_tail_active_count = anim_particle_pool_count_active(g_tail_particle_pool);
    {
        u8 *p = g_anim_particle_packet_ptr;
        p = anim_particle_pool_draw(g_tail_particle_pool, g_shape_draw_work, p, 0.0f);
        g_anim_particle_packet_ptr = p;
        if (p >= g_anim_particle_packet_buf + 0x100000) {
            effect_debug_error(g_msg_packet_oanm_overflow);
        }
    }
    sceGsSyncPath(0, 0);
    return 1;
}
