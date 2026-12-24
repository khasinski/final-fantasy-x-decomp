#include "ovl_resident.h"
#include "externs.h"
#include "scene.h"
#include "vu0.h"

extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_get_saved_back_color(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void particle_mgr_free(void *, void *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern P8PObj *particle_obj_pool_alloc(void);

void yojimbo_summon_petals_loop_task(P8Task *);

void dark_yojimbo_summon_petals_start(void)
{
    YojimboScene *s = g_scene_work;
    FadeActor *petals = &s->parts[1];

    particle_mgr_start(g_particle_mgr, petals, 1, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(petals->position, s->origin);
    petals->rotation[1] = s->yaw;
    petals->position[1] -= 3000.0f;

    particle_mgr_start(g_particle_mgr, &s->parts[0], 0, 0, 0, 0, 0.02f);
    MMI_COPY_VEC_A3(s->parts[0].position, s->origin);
    s->parts[0].rotation[1] = s->yaw;
    s->parts[0].position[1] -= 3000.0f;
}

void dark_yojimbo_summon_portal_close_fade(void)
{
    int color[4];
    YojimboScene *s = g_scene_work;
    P8Fade *fade = &s->fade;

    effect_screen_fade_gray_start(fade, 1, 0, 0.0f, 0.3f);
    fade->start[3] = 0.0f;
    fade->end[3] = 1.0f;
    particle_mgr_free(g_particle_mgr, &s->parts[8]);
    s->parts[1].position[1] = s->origin[1];
    s->parts[0].position[1] = s->origin[1];
    effect_get_saved_back_color(color);
    yiSetBackColor(color);
}

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    YojimboScene *s = g_scene_work;
    P8PObj *m;

    s->petalsTimer--;
    if (s->petalsTimer > 0) {
        return;
    }
    s->petalsTimer = 100;
    m = particle_obj_pool_alloc();
    if (m == 0) {
        return;
    }
    particle_mgr_start(g_particle_mgr, m, 1, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(m->trans.f, s->origin);
    m->rot.v.y = s->yaw;

    m = particle_obj_pool_alloc();
    if (m == 0) {
        return;
    }
    particle_mgr_start(g_particle_mgr, m, 0, 0, 0, 0, 0.02f);
    MMI_COPY_VEC_A3(m->trans.f, s->origin);
    m->rot.v.y = s->yaw;
}

void yojimbo_summon_petals_loop_start(void)
{
    YojimboScene *s = g_scene_work;
    P8Task *t;

    s->petalsTimer = 1;
    t = effect_task_alloc(yojimbo_summon_petals_loop_task);
    t->group = 1;
    effect_task_enqueue(t);
    s->petalsTask = t;
}

void yojimbo_summon_petals_loop_stop(void)
{
    YojimboScene *s = g_scene_work;

    if (s->petalsTask != 0) {
        effect_task_free(s->petalsTask);
        s->petalsTask = 0;
    }
}

void dark_yojimbo_summon_gate_show_raised(void)
{
    YojimboScene *s = g_scene_work;

    effect_target_set_org_mtx(1, s->gateMatrix);
    MMI_COPY_VEC_A3(s->gateRotation, s->casterRotation);
    MMI_COPY_VEC_A3(s->gatePosition, s->casterPosition);
    effect_target_make_scale_rot_mtx(1, s->gateMatrix, s->gateRotation);
    s->gatePosition[1] -= 5.0f;
    effect_target_set_hide_effect(1, 0);
}

void dark_yojimbo_summon_load_gate_tex(void)
{
    void *p = effect_target_get_handle(1);

    Ch_TextureSetImageBase(p, -1, 0x3540);
    Ch_TextureSetClutBase(p, -1, 0x3BD0);
    Ch_TextureLoadImage(p, -1);
    Ch_TextureLoadClut(p, -1);
}

void yojimbo_summon_offset_yojimbo(void)
{
    float v0[4];
    float v1[4];
    YojimboScene *s = g_scene_work;

    v0[0] = 0.0f;
    v0[1] = s->yaw;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    v1[0] = -20.0f;
    v1[1] = 0.0f;
    v1[2] = -10.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s->casterPosition, v1);
}
