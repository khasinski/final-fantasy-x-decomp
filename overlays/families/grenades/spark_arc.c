#include "shared/battle/effect_types.h"
#include "shared/particle/shape_particle.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#include "thrown_item_spark.h"
/* 09286 projectile/particle update task (528 B). */

extern ThrownItemArc g_thrown_item_arc;
extern P8PObj g_particles;
extern u8 g_ovl_mgr[];

extern void sceVu0InterVectorXYZ(void *, void *, void *, float);

void thrown_item_arc_spark_task(P8Task *task)
{
    ThrownItemArc *arc = &g_thrown_item_arc;
    P8PObj *ctx;
    int i;

    if (arc->delay > 0) {
        if (--arc->delay > 0) {
            return;
        }
        effect_get_caster_bone_pos_indexed(arc->casterId, arc->startPos.f);
    }

    ctx = &g_particles;
    sceVu0InterVectorXYZ(&ctx->trans.v.x, arc->targetPos.f, arc->startPos.f, arc->progress);
    ctx->trans.v.y -= bezier_eval_quad(0.0f, 30.0f, 0.0f, arc->progress);
    arc->progress += 0.05f;
    if (arc->progress >= 1.0f) {
        particle_mgr_free(g_ovl_mgr, ctx);
        effect_task_free(task);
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
