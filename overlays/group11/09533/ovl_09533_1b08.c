#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int g_anim_particle_packet_ptr;
extern void *g_smoke_shape_anim;
struct Chr;
extern struct Chr *g_monster4_chr;
extern float g_monster4_pos_history[2][4];

extern void ss_liki_spawn_smoke_particle(void *, void *, float *, float *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_smoke_update(void *pool)
{
    float pos[4];
    float dir[4];

    Ch_ElemGetPos(g_monster4_chr, 0, 0, (struct Vec4 *)pos);
    dir[0] = g_monster4_pos_history[0][0] - g_monster4_pos_history[1][0];
    dir[1] = g_monster4_pos_history[0][1] - g_monster4_pos_history[1][1];
    dir[2] = g_monster4_pos_history[0][2] - g_monster4_pos_history[1][2];
    vec3_normalize_len(dir);
    if (AtelGetEffectFlag(2) == 0) {
        pos[0] += dir[0] * 18.0f;
        pos[1] += dir[1] * 18.0f;
        pos[2] += dir[2] * 18.0f;
    }
    sceVu0ScaleVectorXYZ(dir, dir, -1.0f);
    if (AtelGetEffectFlag(2) != 0) {
        ss_liki_spawn_smoke_particle(pool, g_smoke_shape_anim, pos, dir);
        ss_liki_spawn_smoke_particle(pool, g_smoke_shape_anim, pos, dir);
    }
    ss_liki_spawn_smoke_particle(pool, g_smoke_shape_anim, pos, dir);
    anim_particle_pool_update(pool);
    {
        int prev = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, &g_shape_draw_work, prev, 0.0f);
    }
    return 1;
}
