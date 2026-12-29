#include "three_pass_mesh_state.h"
#include "shared/battle/effect_api.h"

extern MeshEffect09206 *g_scene_work;

extern void shiva_summon_blend_draw_task(P8Task *);

void shiva_summon_blend_draw_start(void)
{
    MeshEffect09206 *work = g_scene_work;
    P8Task *t;

    work->blend.finalWeight = 0;
    work->blend.overlayWeight = 0;
    work->blend.stage = 0;
    work->blend.remaining = 0xA0;
    effect_target_set_calc_norm(-1, 1);
    effect_target_set_calc_norm(1, 1);
    work->mesh.rotation.vectors.overlay[0] = -0.9424779f;
    work->mesh.rotation.vectors.overlay[1] = 0.0f;
    work->mesh.rotation.vectors.overlay[2] = 1.5707964f;
    t = effect_task_alloc(shiva_summon_blend_draw_task);
    effect_task_enqueue(t);
    work->drawTask = t;
}
