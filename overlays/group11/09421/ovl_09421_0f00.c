#include "animated_particle_slot.h"
/* 09421 particle spawner task (596 B). */

#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x130];
    float pos2[4];
    s32 w140;
    s32 w144;
} Ovl09421Ctx_0f00;

typedef struct {
    u8 pad00[0x14];
    Ovl09421Ctx_0f00 *w14;
} Ovl09421TaskObj;

typedef struct {
    void *w00;
} OvlTex;

extern u8 g_ovl_mgr[];

extern void effect_task_free(Ovl09421TaskObj *);
extern OvlTex *particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void pollen_emit_cloud_task(Ovl09421TaskObj *task)
{
    Ovl09421Ctx_0f00 *ctx = task->w14;
    float *pos2;
    s32 i;
    s32 c50;
    AnimatedParticleSlot *p;

    if (ctx->w140 > 0) {
        ctx->w140--;
        return;
    }
    ctx->w144--;
    if (ctx->w144 <= 0) {
        effect_task_free(task);
        return;
    }
    pos2 = ctx->pos2;
    i = 0;
    c50 = 0x50;
    {
        /* DEBT(REG): Keep m in $21 across manager lookups. */
        register u8 *m __asm__("$21") = g_ovl_mgr;
    }
    for (; i < 1 && (p = animated_particle_pool_alloc()) != 0; i++) {
        shape_player_init(&p->animation, particle_mgr_get_shape_anim(g_ovl_mgr, 0)->w00);
        MMI_COPY_VEC_A3(p->pos, pos2);
        p->pos[0] += op_random(20.0f);
        p->pos[1] += op_random(5.0f);
        p->pos[2] += op_random(20.0f);
        p->velocity[0] = op_random(0.1f);
        p->velocity[1] = op_random_p(0.5f) + 0.5f;
        p->velocity[2] = op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -0.0005f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.7f;
        p->life = c50;
        p->colorDuration = c50;
        p->startColor.rgba[0] = 0xB0;
        p->startColor.rgba[1] = 0xB0;
        p->startColor.rgba[2] = (func_002EFD78() % 16) + 0x38;
        p->startColor.rgba[3] = 0x60;
        p->endColor.rgba[0] = p->startColor.rgba[0];
        p->endColor.rgba[1] = p->startColor.rgba[1];
        p->endColor.rgba[2] = p->startColor.rgba[2];
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }
}
