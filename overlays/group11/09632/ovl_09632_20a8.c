#include "p8_types.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"

extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_get_saved_back_color(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void particle_mgr_free(void *, void *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern DarkYojimboParticle *particle_obj_pool_alloc(void);

void yojimbo_summon_petals_loop_task(P8Task *);

void dark_yojimbo_summon_petals_start(void)
{
    DarkYojimboWork *s = g_scene_work;
    DarkYojimboParticle *m1 = &s->particles[1];

    particle_mgr_start(&g_particle_mgr, m1, 1, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(m1->trans, s->origin.f);
    m1->rot[1] = s->yaw;
    m1->trans[1] -= 3000.0f;

    particle_mgr_start(&g_particle_mgr, &s->particles[0], 0, 0, 0, 0, 0.02f);
    MMI_COPY_VEC_A3(s->particles[0].trans, s->origin.f);
    s->particles[0].rot[1] = s->yaw;
    s->particles[0].trans[1] -= 3000.0f;
}

void dark_yojimbo_summon_portal_close_fade(void)
{
    u8 buf[0x10];
    DarkYojimboWork *s = g_scene_work;
    P8Fade *d = &s->fade;

    effect_screen_fade_gray_start(d, 1, 0, 0.0f, 0.3f);
    d->start[3] = 0.0f;
    d->end[3] = 1.0f;
    particle_mgr_free(&g_particle_mgr, &s->particles[8]);
    s->particles[1].trans[1] = s->origin.f[1];
    s->particles[0].trans[1] = s->origin.f[1];
    effect_get_saved_back_color(buf);
    yiSetBackColor(buf);
}

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    DarkYojimboWork *s = g_scene_work;
    DarkYojimboParticle *m;

    s->petalsFrames--;
    if (s->petalsFrames > 0) {
        return;
    }
    s->petalsFrames = 100;
    m = particle_obj_pool_alloc();
    if (m == 0) {
        return;
    }
    particle_mgr_start(&g_particle_mgr, m, 1, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(m->trans, s->origin.f);
    m->rot[1] = s->yaw;

    m = particle_obj_pool_alloc();
    if (m == 0) {
        return;
    }
    particle_mgr_start(&g_particle_mgr, m, 0, 0, 0, 0, 0.02f);
    MMI_COPY_VEC_A3(m->trans, s->origin.f);
    m->rot[1] = s->yaw;
}

void yojimbo_summon_petals_loop_start(void)
{
    DarkYojimboWork *s = g_scene_work;
    P8Task *t;

    s->petalsFrames = 1;
    t = effect_task_alloc(yojimbo_summon_petals_loop_task);
    t->group = 1;
    effect_task_enqueue(t);
    s->petalsTask = t;
}

void yojimbo_summon_petals_loop_stop(void)
{
    DarkYojimboWork *s = g_scene_work;

    if (s->petalsTask != 0) {
        effect_task_free(s->petalsTask);
        s->petalsTask = 0;
    }
}

void dark_yojimbo_summon_gate_show_raised(void)
{
    DarkYojimboWork *s = g_scene_work;

    effect_target_set_org_mtx(1, &s->gateMatrix);
    MMI_COPY_VEC_A3(s->gateRotation.f, s->casterRotation.f);
    MMI_COPY_VEC_A3(s->gatePosition.f, s->casterPosition.f);
    effect_target_make_scale_rot_mtx(1, &s->gateMatrix, s->gateRotation.f);
    s->gatePosition.v.y -= 5.0f;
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
    DarkYojimboWork *s = g_scene_work;

    v0[0] = 0.0f;
    v0[1] = s->yaw;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    v1[0] = -20.0f;
    v1[1] = 0.0f;
    v1[2] = -10.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s->casterPosition.f, v1);
}
