#include "knife_attachment.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "knife_particles.h"
#include "shared/draw/vu0_overlay.h"
extern u8 g_hit_sound_cmds[];

extern void effect_target_set_hide_effect(s32, s32);
extern void effect_target_get_root_mtx(s32, float (*)[4]);
extern void effect_sound_seq_init(void *, void *, void *);
extern s32 effect_apply_damage(s32, s32);

/* out.xyz = a.xyz + b.xyz */
static __inline__ void vec_add(float *out, float *a, float *b)
{
    VU0_ADD_XYZ_SRC_FIRST(out, a, b);
}

/* out.xyz = v.xyz / divisor, given as the bits of a float */
static __inline__ void vec_div(float *out, float *v, int divisor)
{
    OVL_DIV_XYZ(out, v, divisor);
}

void kozuka_impact_start(void) {
    float world[4][4];
    float transform[4][4];
    float center[4];
    TriangleScene *scene = g_scene;
    P8PObj *actor;
    Selected *selection;
    s32 i;
    P8Task *task;
    s32 delay;

    if (scene->modelTask != 0) {
        effect_task_free(scene->modelTask);
        scene->modelTask = 0;
    }
    effect_target_set_hide_effect(1, 1);
    effect_target_get_root_mtx(0, world);
    actor = &scene->actors[3];
    selection = scene->selected;
    delay = 0;
    for (i = 0; i < 3; i++, actor++, selection++) {
        sceVu0MulMatrix(transform, world, *selection->matrix);
        vec_add(center, *selection->points[0], *selection->points[1]);
        vec_add(center, center, *selection->points[2]);
        vec_div(center, center, 0x40400000); /* 3.0f */
        particle_mgr_start(g_particle_mgr, actor, 2, (op_random_p(0.5f) + 0.8f) * 0.01f, delay, 0, 0);
        actor->rot.f[1] = scene->yaw;
        actor->offset.f[2] = 5.0f;
        sceVu0ApplyMatrix(actor->trans.f, transform, center);
        actor->trans.f[3] = 1.0f;
        actor->param.index = i;
        actor->on_tick = kozuka_impact_track_cb;
        if (i == 0) {
            effect_sound_seq_init(scene->attachment, &g_effect_oef2_data, g_hit_sound_cmds);
            actor->attachment = scene->attachment;
        }
        delay = rand() % 5;
    }

    effect_apply_damage(-5, 0);
    scene->holdFrames = TRIANGLE_HOLD_FRAMES;
    scene->fadeFrames = TRIANGLE_FADE_FRAMES;
    task = effect_task_alloc(kozuka_embedded_knives_task);
    scene->triangleTask = task;
    effect_task_enqueue(task);
}
