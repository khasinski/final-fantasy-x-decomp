#include "triangle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"
extern u8 D_01B004F0[];

extern void effect_target_set_hide_effect(s32, s32);
extern void effect_target_get_root_mtx(s32, float (*)[4]);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_apply_damage(s32, s32);

void kozuka_impact_start(void) {
    float world[4][4];
    float transform[4][4];
    float center[4];
    TriangleScene *scene = D_01B0A068;
    TriangleActor *actor;
    Selected *selection;
    s32 i;
    SceneTask *task;
    float bias, scale, initial;
    s32 delay;
    /* DEBT(REG): Retain the first actor attachment across setup calls. */
    register u8 *attachment __asm__("$22");

    if (scene->modelTask != 0) {
        effect_task_free(scene->modelTask);
        scene->modelTask = 0;
    }
    effect_target_set_hide_effect(1, 1);
    bias = 0.8f;
    effect_target_get_root_mtx(0, world);
    scale = 0.01f;
    initial = 5.0f;
    actor = &scene->actors[3];
    selection = scene->selected;
    delay = 0;
    i = 0;
    attachment = scene->attachment;
    for (; i < 3; i++, actor++, selection++) {
        sceVu0MulMatrix(transform, world, *selection->matrix);
        {
            /* DEBT(REG): Load vertex zero through a0 before the VU sum. */
            register float *p0 __asm__("$4") = (*selection->points[0]);
            float *p1 = (*selection->points[1]);
            OVL_ADD_XYZ_SPLIT_IN2(center, p0, p1);
        }
        {
            /* DEBT(REG): Load vertex two through v1 after the partial sum. */
            register float *p2 __asm__("$3") = (*selection->points[2]);
            OVL_ADD_XYZ_SPLIT(center, center, p2);
        }
        {
            s32 sc = 0x40400000;
            /* DEBT(ORDER): Prepare the divisor before loading the vertex sum. */
            OVL_DIV_XYZ_SPLIT(center, center, sc);
        }

        particle_mgr_start(D_01B09F20, actor, 2, delay, 0, 0, (op_random_p(0.5f) + bias) * scale);
        actor->yaw = scene->yaw;
        actor->unkE8 = initial;
        sceVu0ApplyMatrix(actor->position, transform, center);
        actor->position[3] = 1.0f;
        actor->selectionIndex = i;
        actor->update = kozuka_impact_track_cb;
        if (i == 0) {
            effect_sound_seq_init(attachment, &D_01B0FCB0, D_01B004F0);
            actor->attachment = attachment;
        }
        delay = func_002EFD78() % 5;
    }

    effect_apply_damage(-5, 0);
    {
        /* DEBT(REG): Use v1 for the hold duration while v0 holds the fade duration. */
        register s32 hold __asm__("$3") = TRIANGLE_HOLD_FRAMES;
        s32 fade = TRIANGLE_FADE_FRAMES;
        scene->holdFrames = hold;
        scene->fadeFrames = fade;
    }
    task = effect_task_alloc(kozuka_embedded_knives_task);
    scene->triangleTask = task;
    effect_task_enqueue(task);
}
