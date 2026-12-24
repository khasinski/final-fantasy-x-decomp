#include "p8_types.h"
#include "shape_particle.h"
#include "ovl_vec.h"
#include "ovl_resident.h"
/* 09286 projectile/particle update task (528 B). */

typedef struct {
    Vec4 v00;
    Vec4 v10;
    float f20;
    int w24;
    int w28;
} Ovl09286State_0c78;

extern Ovl09286State_0c78 g_thrown_item_arc;
extern P8PObj g_particles;
extern u8 g_ovl_mgr[];

extern void effect_get_caster_bone_pos_indexed(int, void *);
extern void sceVu0InterVectorXYZ(void *, void *, void *, float);
extern float bezier_eval_quad(float, float, float, float);
extern void particle_mgr_free(void *, void *);
extern int effect_task_free(void *);
extern ShapeParticle *simple_particle_pool_alloc(void);
extern int *particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(void *, int);

void thrown_item_arc_spark_task(void *arg0)
{
    Ovl09286State_0c78 *st = &g_thrown_item_arc;
    P8PObj *ctx;
    int i;

    if (st->w24 > 0) {
        if (--st->w24 > 0) {
            return;
        }
        effect_get_caster_bone_pos_indexed(st->w28, &st->v10);
    }

    ctx = &g_particles;
    sceVu0InterVectorXYZ(&ctx->trans.v.x, &st->v00, &st->v10, st->f20);
    ctx->trans.v.y -= bezier_eval_quad(0.0f, 30.0f, 0.0f, st->f20);
    st->f20 += 0.05f;
    if (st->f20 >= 1.0f) {
        particle_mgr_free(g_ovl_mgr, ctx);
        effect_task_free(arg0);
    } else {
        i = 0;
        do {
            ShapeParticle *p = simple_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(p, *particle_mgr_get_shape_anim(g_ovl_mgr, 0));
            sceVu0CopyVector(&p->position[0], &ctx->trans.v.x);
            p->position[0] += op_random(1.0f);
            p->position[1] += op_random(1.0f);
            p->position[2] += op_random(1.0f);
            p->velocity[0] = (frnd() - 1.5f) * 0.5f;
            p->velocity[1] = (frnd() - 1.5f) * 0.5f;
            p->velocity[2] = (frnd() - 1.5f) * 0.5f;
            p->angle = 0.0f;
            p->scale = 0.01f;
            p->life = 24;
            p->colorDuration = 24;
            p->endColor.rgba[3] = 0;
            i++;
        } while (i < 4);
    }
}
