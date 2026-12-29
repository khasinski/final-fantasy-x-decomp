#include "common.h"

#include "shared/battle/resident_api.h"
#include "particle_resources.h"

extern float g_bubble_alpha_curve[];

extern void ss_liki_spawn_bubble_particle(AnimatedParticlePool *, ShapeAnimation *, float *, float *);

int ss_liki_bubble_update(AnimatedParticlePool *pool)
{
    float pos[4];
    float dir[4];
    int i;
    AnimatedParticle *particle;

    Ch_ElemGetPos(g_monster4_chr, 0, 0, (struct Vec4 *)pos);
    dir[0] = g_monster4_pos_history[0][0] - g_monster4_pos_history[1][0];
    dir[1] = g_monster4_pos_history[0][1] - g_monster4_pos_history[1][1];
    dir[2] = g_monster4_pos_history[0][2] - g_monster4_pos_history[1][2];
    vec3_normalize_len(dir);
    sceVu0ScaleVectorXYZ(dir, dir, -1.0f);
    ss_liki_spawn_bubble_particle(pool, g_bubble_shape_anim, pos, dir);
    ss_liki_spawn_bubble_particle(pool, g_bubble_shape_anim, pos, dir);
    ss_liki_spawn_bubble_particle(pool, g_bubble_shape_anim, pos, dir);
    ss_liki_spawn_bubble_particle(pool, g_bubble_shape_anim, pos, dir);
    ss_liki_spawn_bubble_particle(pool, g_bubble_shape_anim, pos, dir);
    particle = pool->items;
    for (i = 0; i < pool->count; i++, particle++) {
        if (particle->active != 0) {
            particle->anim.alpha = g_bubble_alpha_curve[16 - particle->remaining];
        }
    }
    anim_particle_pool_update(pool);
    {
        void *packet = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, &g_shape_draw_work.draw, packet, 0.0f);
    }
    return 1;
}
