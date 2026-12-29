#include "shared/battle/resident_api.h"
#include "packet_state.h"
#include "scene_work.h"
#include "vu0.h"

extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_get_saved_back_color(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void *particle_mgr_start(void *, void *, int, float, int, int, int);
extern int particle_mgr_free(void *, void *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern P8PObj *particle_obj_pool_alloc(void);

void yojimbo_summon_petals_loop_task(P8Task *);

void dark_yojimbo_summon_petals_start(void)
{
    YojimboScene *scene = g_scene_work;
    FadeActor *petals = &scene->parts[1];

    particle_mgr_start(g_particle_mgr, petals, 1, 0.01f, 0, 0, 0);
    MMI_COPY_VEC_A3(petals->position, scene->origin);
    petals->rotation[1] = scene->yaw;
    petals->position[1] -= 3000.0f;

    particle_mgr_start(g_particle_mgr, &scene->parts[0], 0, 0.02f, 0, 0, 0);
    MMI_COPY_VEC_A3(scene->parts[0].position, scene->origin);
    scene->parts[0].rotation[1] = scene->yaw;
    scene->parts[0].position[1] -= 3000.0f;
}

void dark_yojimbo_summon_portal_close_fade(void)
{
    int color[4];
    YojimboScene *scene = g_scene_work;
    P8Fade *fade = &scene->fade;

    effect_screen_fade_gray_start(fade, 0.0f, 0.3f, 1, 0);
    fade->start[3] = 0.0f;
    fade->end[3] = 1.0f;
    particle_mgr_free(g_particle_mgr, &scene->parts[8]);
    scene->parts[1].position[1] = scene->origin[1];
    scene->parts[0].position[1] = scene->origin[1];
    effect_get_saved_back_color(color);
    yiSetBackColor(color);
}

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    YojimboScene *scene = g_scene_work;
    P8PObj *petals;

    scene->petalsTimer--;
    if (scene->petalsTimer > 0) {
        return;
    }
    scene->petalsTimer = 100;
    petals = particle_obj_pool_alloc();
    if (petals == 0) {
        return;
    }
    particle_mgr_start(g_particle_mgr, petals, 1, 0.01f, 0, 0, 0);
    MMI_COPY_VEC_A3(petals->trans.f, scene->origin);
    petals->rot.v.y = scene->yaw;

    petals = particle_obj_pool_alloc();
    if (petals == 0) {
        return;
    }
    particle_mgr_start(g_particle_mgr, petals, 0, 0.02f, 0, 0, 0);
    MMI_COPY_VEC_A3(petals->trans.f, scene->origin);
    petals->rot.v.y = scene->yaw;
}

void yojimbo_summon_petals_loop_start(void)
{
    YojimboScene *scene = g_scene_work;
    P8Task *task;

    scene->petalsTimer = 1;
    task = effect_task_alloc(yojimbo_summon_petals_loop_task);
    task->group = 1;
    effect_task_enqueue(task);
    scene->petalsTask = task;
}

void yojimbo_summon_petals_loop_stop(void)
{
    YojimboScene *scene = g_scene_work;

    if (scene->petalsTask != 0) {
        effect_task_free(scene->petalsTask);
        scene->petalsTask = 0;
    }
}

void dark_yojimbo_summon_gate_show_raised(void)
{
    YojimboScene *scene = g_scene_work;

    effect_target_set_org_mtx(1, scene->gateMatrix);
    MMI_COPY_VEC_A3(scene->gateRotation, scene->casterRotation);
    MMI_COPY_VEC_A3(scene->gatePosition, scene->casterPosition);
    effect_target_make_scale_rot_mtx(1, scene->gateMatrix, scene->gateRotation);
    scene->gatePosition[1] -= 5.0f;
    effect_target_set_hide_effect(1, 0);
}

void dark_yojimbo_summon_load_gate_tex(void)
{
    void *chr = effect_target_get_handle(1);

    Ch_TextureSetImageBase(chr, -1, 0x3540);
    Ch_TextureSetClutBase(chr, -1, 0x3BD0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);
}

void yojimbo_summon_offset_yojimbo(void)
{
    float rot[4];
    float offset[4];
    YojimboScene *scene = g_scene_work;

    rot[0] = 0.0f;
    rot[1] = scene->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[0] = -20.0f;
    offset[1] = 0.0f;
    offset[2] = -10.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rot, scene->casterPosition, offset);
}
