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
} PtObj_09419_1c68;

typedef struct {
    int count;
    PtObj_09419_1c68 *objs;
} PtPool_09419_1c68;

extern float g_bubble_alpha_curve[];
extern u8 g_shape_draw_work;
extern void *g_bubble_shape_anim;
struct Chr;
extern struct Chr *g_tidus_chr;
extern int g_s0_tt_scene;
extern int g_s1_tt_scene;
extern char g_msg_empty[];

extern void geosgano_escape_spawn_tidus_bubble(void *, void *, float *);
extern void geosgano_escape_spawn_tidus_burst_bubble(void *, void *, float *);
extern void anim_particle_pool_update(void *);
extern int anim_particle_pool_draw(void *, void *, int, float);
struct Chr;
struct Vec4;

int geosgano_escape_tidus_bubble_update(PtPool_09419_1c68 *pool)
{
    float pos[4];
    int i;
    PtObj_09419_1c68 *obj;

    Ch_ElemGetPos(g_tidus_chr, 1, 0, (struct Vec4 *)pos);
    if (g_s0_tt_scene < 0x50) {
        for (i = 0; i < 12; i++) {
            geosgano_escape_spawn_tidus_bubble(pool, g_bubble_shape_anim, pos);
        }
    }
    if (AtelGetEffectFlag(1) != 0 && g_s1_tt_scene < 0x19) {
        for (i = 0; i < 15; i++) {
            geosgano_escape_spawn_tidus_burst_bubble(pool, g_bubble_shape_anim, pos);
        }
    }
    obj = pool->objs;
    for (i = 0; i < pool->count; i++, obj++) {
        if (obj->active != 0) {
            int idx = 32 - obj->w34;
            obj->f84 = g_bubble_alpha_curve[idx];
            if (idx >= 32) {
                effect_debug_error(g_msg_empty);
            } else if (idx < 0) {
                effect_debug_error(g_msg_empty);
            }
        }
    }
    anim_particle_pool_update(pool);
    {
        int prev = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, &g_shape_draw_work, prev, 50.0f);
    }
    return AtelGetEffectFlag(2) == 0;
}
