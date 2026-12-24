#include "animated_particle_slot.h"
#include "p8_types.h"
#include "vu0.h"

#include "ovl_resident.h"
#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

typedef struct Sub6040 {
    u8 pad00[0x210];
    u8 b210, b211, b212, b213;
    u8 pad214[0x08];
    s32 w21C;
    float f220;
    u8 pad224[0x04];
    s32 w228;
} Sub6040;

typedef struct Global3008 {
    u8 pad00[0x6040];
    Sub6040 sub6040;          /* 0x6040..0x626C */
    u8 pad626C[0x30];
    s32 w629C;                /* 0x629C */
    s32 w62A0;                /* 0x62A0 */
} Global3008;

extern Global3008 *g_scene_work;
extern u8 g_particle_mgr[];

extern void effect_task_free(void);
extern void diamond_dust_get_hand_pos(float *);
extern void animated_trail_draw(void *, float (*)[4], float *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void animated_trail_init(void *, void *, float *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void diamond_dust_hand_trail_task(P8Task *task)
{
    float mtx[4][4];          /* sp+0x00 */
    float pos[4];             /* sp+0x40 */
    Global3008 *g = g_scene_work;

    if (g->w629C > 0) {
        g->w629C--;
    }
    if (g->w629C <= 0) {
        if (g->sub6040.w228 >= 2) {
            g->sub6040.w228 -= 2;
        } else {
            effect_task_free();
            return;
        }
    }

    sceVu0UnitMatrix(mtx);
    mtx[2][2] = 0.03f;
    mtx[1][1] = 0.03f;
    mtx[0][0] = 0.03f;
    diamond_dust_get_hand_pos(pos);
    animated_trail_draw(&g->sub6040, mtx, pos);

    if (g->w62A0 > 0) {
        AnimatedParticleSlot *p;
        g->w62A0--;
        p = animated_particle_pool_alloc();
        if (p != 0) {
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 1));
            COPY_VEC(p->pos, pos);
            p->pos[0] += op_random(1.0f);
            p->pos[1] += op_random(1.0f);
            p->pos[2] += op_random(1.0f);
            p->velocity[0] = op_random(0.1f);
            p->velocity[1] = op_random(0.1f);
            p->velocity[2] = op_random(0.1f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * 0.01f;
            p->acceleration[1] = p->velocity[1] * 0.01f;
            p->acceleration[2] = p->velocity[2] * 0.01f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.01f;
            p->life = 19;
            p->colorDuration = 0;
        }
    }
}

void diamond_dust_hand_trail_start(void)
{
    float pos[4];             /* sp+0x00 */
    Global3008 *g = g_scene_work;
    Sub6040 *s0 = &g->sub6040;
    ShapeAnimation *tex;

    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 2);
    diamond_dust_get_hand_pos(pos);
    animated_trail_init(s0, tex, pos);
    s0->b213 = 64;
    s0->b212 = 64;
    s0->b211 = 64;
    s0->b210 = 64;
    s0->w228 = 160;
    s0->w21C = 0;
    g->w629C = 500;
    g->w62A0 = 544;
    s0->f220 = 0.15f;
    effect_task_enqueue(effect_task_alloc(diamond_dust_hand_trail_task));
}
