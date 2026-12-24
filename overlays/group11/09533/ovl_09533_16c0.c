#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    int active;
    u8 pad04[0x30];
    int w34;
    u8 pad38[0x4C];
    float f84;
    u8 pad88[0x38];
} PtObj_09533_16c0;

typedef struct {
    int count;
    PtObj_09533_16c0 *objs;
} PtPool_09533_16c0;

extern float g_bubble_alpha_curve[];
extern int g_anim_particle_packet_ptr;
extern void *g_bubble_shape_anim;
struct Chr;
extern struct Chr *g_monster4_chr;
extern float g_monster4_pos_history[2][4];

extern void ss_liki_spawn_bubble_particle(void *, void *, float *, float *);
struct Chr;
struct Vec4;

int ss_liki_bubble_update(PtPool_09533_16c0 *pool)
{
    float pos[4];
    float dir[4];
    int i;
    PtObj_09533_16c0 *obj;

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
    obj = pool->objs;
    for (i = 0; i < pool->count; i++, obj++) {
        if (obj->active != 0) {
            obj->f84 = g_bubble_alpha_curve[16 - obj->w34];
        }
    }
    anim_particle_pool_update(pool);
    {
        int prev = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, &g_shape_draw_work, prev, 0.0f);
    }
    return 1;
}
