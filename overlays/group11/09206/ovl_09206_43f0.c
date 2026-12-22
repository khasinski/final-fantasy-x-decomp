#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;

extern void func_01B04078(P8Task *);
extern void effect_target_set_calc_norm(s32, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void func_01B043F0(void)
{
    MeshEffect09206 *s0 = D_01B0C888;
    P8Task *t;

    s0->blend.finalWeight = 0;
    s0->blend.overlayWeight = 0;
    s0->blend.stage = 0;
    s0->blend.remaining = 0xA0;
    effect_target_set_calc_norm(-1, 1);
    effect_target_set_calc_norm(1, 1);
    s0->mesh.rotation.vectors.overlay[0] = -0.9424779f;
    s0->mesh.rotation.vectors.overlay[1] = 0.0f;
    s0->mesh.rotation.vectors.overlay[2] = 1.5707964f;
    t = effect_task_alloc(func_01B04078);
    effect_task_enqueue(t);
    s0->drawTask = t;
}
