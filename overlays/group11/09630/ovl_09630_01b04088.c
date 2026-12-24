#include "three_pass_mesh_state.h"

extern MeshEffect09630 *g_scene_work;
extern void effect_target_set_calc_norm(int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void dark_shiva_summon_blend_draw_task(P8Task *);

void shiva_summon_blend_draw_start(void)
{
    MeshEffect09630 *s0 = g_scene_work;
    P8Task *h;

    s0->blend.finalWeight = 0;
    s0->blend.overlayWeight = 0;
    s0->blend.stage = 0;
    s0->blend.remaining = 0xA0;
    effect_target_set_calc_norm(-1, 1);
    effect_target_set_calc_norm(1, 1);
    s0->mesh.rotation.vectors.overlay[1] = 0;
    s0->mesh.rotation.vectors.overlay[0] = -0.9424779f;
    s0->mesh.rotation.vectors.overlay[2] = 1.5707964f;
    h = effect_task_alloc(dark_shiva_summon_blend_draw_task);
    effect_task_enqueue(h);
    s0->drawTask = h;
}
