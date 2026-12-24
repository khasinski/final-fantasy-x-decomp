#include "common.h"
#include "externs.h"

typedef struct {
    int active;
    u8 pad04[0x30];
    int remaining;
    u8 pad38[0x4C];
    float alpha;
    u8 pad88[0x38];
} Particle_09395;

typedef struct {
    int count;
    Particle_09395 *items;
} Pool;

extern int g_target_count, g_target_death_flags[3], g_tt_scene;
extern float g_soul_positions[3][4], g_wisp_alpha_curve[17];
extern Pool g_wisp_pool;
extern int g_anim_particle_packet_ptr;
extern void mega_death_wisp_spawn(Pool *, void *, float *);
extern void anim_particle_pool_update(Pool *);
extern int anim_particle_pool_draw(Pool *, void *, int, float);

int mega_death_wisp_pool_update(Pool *pool)
{
    int i;
    Particle_09395 *particle;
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

    particle = pool->items;
    for (i = 0; i < pool->count; i++, particle++) {
        if (particle->active) {
            particle->alpha = g_wisp_alpha_curve[16 - particle->remaining];
        }
    }
    anim_particle_pool_update(&g_wisp_pool);
    {
        int packet = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_wisp_pool, g_wisp_draw_work, packet, 0.0f);
    }
    return 1;
}
