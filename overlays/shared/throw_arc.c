#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
#include "thrown_item_scene.h"
/* Shared 09285-family parabolic arc task (240 B, 5 containers). */

extern ThrownItemArc g_thrown_item_arc;
extern P8PObj g_particles[];
extern P8PppMgr g_ovl_mgr;

extern void sceVu0InterVectorXYZ(void *, void *, void *, float);

void thrown_item_arc_task(P8Task *task)
{
    ThrownItemArc *arc = &g_thrown_item_arc;
    P8PObj *ctx;

    if (arc->delay > 0) {
        arc->delay--;
        if (arc->delay > 0) {
            return;
        }
        effect_get_caster_bone_pos_indexed(arc->casterId, arc->startPos.f);
    }
    ctx = g_particles;
    sceVu0InterVectorXYZ(&ctx->trans.v.x, arc->targetPos.f, arc->startPos.f, arc->progress);
    ctx->trans.v.y -= bezier_eval_quad(0.0f, 30.0f, 0.0f, arc->progress);
    arc->progress += 0.05f;
    if (arc->progress >= 1.0f) {
        particle_mgr_free(&g_ovl_mgr, ctx);
        effect_task_free(task);
    }
}
