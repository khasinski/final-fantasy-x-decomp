#include "shared/particle/animated/animated_particle.h"
#include "families/death_magic/reaper_scale_globals.h"
#include "shared/battle/effect_api.h"

extern int g_target_count, g_target_death_flags[3], g_tt_scene;
extern float g_soul_positions[3][4], g_wisp_alpha_curve[17];
extern AnimatedParticlePool g_wisp_pool;
extern void *g_anim_particle_packet_ptr;
extern void mega_death_wisp_spawn(AnimatedParticlePool *, void *, float *);

int mega_death_wisp_pool_update(AnimatedParticlePool *pool)
{
    int i;
    AnimatedParticle *particle;
#ifdef FFX_EFFECT_JP
    for (i = 0; i < 3; i++) {
        if (g_target_count - 1 < i) {
            return 1;
        }
        if (g_target_death_flags[i] && g_tt_scene % 5 == 0) {
            mega_death_wisp_spawn(&g_wisp_pool, g_wisp_shape_anim, g_soul_positions[i]);
        }
    }

#else
    {
        int *enabled;
        float (*position)[4];
        int *first_target = g_target_death_flags;

        position = g_soul_positions;
        i = 0;
        enabled = first_target;
        do {
            if (g_target_count - 1 < i) {
                return 1;
            }
            i++;
            if (*enabled++) {
                if (g_tt_scene % 5 == 0) {
                    __asm__("" : : : "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    mega_death_wisp_spawn(&g_wisp_pool, g_wisp_shape_anim, *position);
                }
            }
            position++;
        } while (i < 3);
    }

#endif
    particle = pool->items;
    for (i = 0; i < pool->count; i++, particle++) {
        if (particle->active) {
            particle->anim.alpha = g_wisp_alpha_curve[16 - particle->remaining];
        }
    }
    anim_particle_pool_update(&g_wisp_pool);
    {
        void *packet = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_wisp_pool, g_wisp_draw_work, packet, 0.0f);
    }
    return 1;
}
