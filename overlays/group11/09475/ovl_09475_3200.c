#include "triangle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"
extern u8 g_hit_sound_cmds[];

extern void effect_target_set_hide_effect(s32, s32);
extern void effect_target_get_root_mtx(s32, float (*)[4]);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_apply_damage(s32, s32);

/* out.xyz = a.xyz + b.xyz */
static __inline__ void vec_add(float *out, float *a, float *b)
{
    OVL_ADD_XYZ_DST_SECOND(out, a, b);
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
    TriangleActor *actor;
    Selected *selection;
    s32 i;
    SceneTask *task;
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
        particle_mgr_start(g_particle_mgr, actor, 2, delay, 0, 0, (op_random_p(0.5f) + 0.8f) * 0.01f);
        actor->yaw = scene->yaw;
        actor->unkE8 = 5.0f;
        sceVu0ApplyMatrix(actor->position, transform, center);
        actor->position[3] = 1.0f;
        actor->selectionIndex = i;
        actor->update = kozuka_impact_track_cb;
        if (i == 0) {
            effect_sound_seq_init(scene->attachment, &g_effect_oef2_data, g_hit_sound_cmds);
            actor->attachment = scene->attachment;
        }
        delay = rand() % 5;
    }

    effect_apply_damage(-5, 0);
    {
        /* DEBT(REG): Use v1 for the hold duration while v0 holds the fade duration. */
        register s32 hold __asm__("$3") = TRIANGLE_HOLD_FRAMES;
        scene->holdFrames = hold;
        scene->fadeFrames = TRIANGLE_FADE_FRAMES;
    }
    task = effect_task_alloc(kozuka_embedded_knives_task);
    scene->triangleTask = task;
    effect_task_enqueue(task);
}
