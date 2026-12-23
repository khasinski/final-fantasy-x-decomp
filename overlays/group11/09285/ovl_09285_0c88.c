#include "p8_types.h"
/* Shared 09285-family parabolic arc task (240 B, 5 containers). */

typedef struct {
    float src[4];
    float dst[4];
    float t;
    int delay;
    int idx;
} Ovl09285Arc;

extern Ovl09285Arc g_thrown_item_arc;
extern P8PObj g_particles[];
extern u8 g_ovl_mgr[];

extern void effect_get_caster_bone_pos_indexed(int, void *);
extern void sceVu0InterVectorXYZ(void *, void *, void *, float);
extern float bezier_eval_quad(float, float, float, float);
extern void particle_mgr_free(void *, void *);
extern void effect_task_free(void *);

void thrown_item_arc_task(void *task)
{
    Ovl09285Arc *arc = &g_thrown_item_arc;
    P8PObj *ctx;

    if (arc->delay > 0) {
        arc->delay--;
        if (arc->delay > 0) {
            return;
        }
        effect_get_caster_bone_pos_indexed(arc->idx, arc->dst);
    }
    ctx = g_particles;
    sceVu0InterVectorXYZ(&ctx->trans.v.x, arc->src, arc->dst, arc->t);
    ctx->trans.v.y -= bezier_eval_quad(0.0f, 30.0f, 0.0f, arc->t);
    arc->t += 0.05f;
    if (arc->t >= 1.0f) {
        particle_mgr_free(g_ovl_mgr, ctx);
        effect_task_free(task);
    }
}
