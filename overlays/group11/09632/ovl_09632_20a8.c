#include "p8_types.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
static inline void copy_vec(void *src, void *dst)
{
    /* DEBT(FAKE): Hand-scheduled quadword copy keeps the value in a3 until the paired sq. */
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc computes dst (a2/v1) before src (v0) (merging swaps v0/a2 and v0/v1). */
    MMI_COPY_LQ_A3_SRC(src);
    MMI_COPY_SQ_A3(dst);
}

typedef struct {
    u8 pad00[0x0C];
    float f0C;
    u8 pad10[0x0C];
    float f1C;
} SubObjD80;

typedef struct {
    P8PObj sub000;
    P8PObj sub130;
    u8 pad260[0x720];
    P8PObj sub980;
    u8 padAB0[0x60];
    u8 subB10[0xC0];
    float vecBD0[4];
    float vecBE0[4];
    float vecBF0[4];
    float vecC00[4];
    float vecC10[4];
    u8 padC20[0x160];
    SubObjD80 subD80;
    u8 padDA0[0x60];
    P8Task *taskE00;
    int wE04;
    float fE08;
    int wE0C;
    int wE10;
    int wE14;
} Ovl09632State_20a8;

extern Ovl09632State_20a8 *D_01B096A0;

extern s32 Ch_TextureSetImageBase(void *, int, int);
extern s32 Ch_TextureSetClutBase(void *, int, int);
extern void Ch_TextureLoadClut(void *, int);
extern void yiSetBackColor(void *);

extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_get_saved_back_color(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void particle_mgr_free(void *, void *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern P8PObj *particle_obj_pool_alloc(void);

void yojimbo_summon_petals_loop_task(P8Task *);

void dark_yojimbo_summon_petals_start(void)
{
    Ovl09632State_20a8 *s = D_01B096A0;
    P8PObj *m1 = &s->sub130;

    particle_mgr_start(D_01B09558, m1, 1, 0, 0, 0, 0.01f);
    copy_vec(s->vecC10, m1->trans.f);
    m1->rot.v.y = s->fE08;
    m1->trans.f[1] -= 3000.0f;

    particle_mgr_start(D_01B09558, &s->sub000, 0, 0, 0, 0, 0.02f);
    copy_vec(s->vecC10, s->sub000.trans.f);
    s->sub000.rot.v.y = s->fE08;
    s->sub000.trans.f[1] -= 3000.0f;
}

void dark_yojimbo_summon_portal_close_fade(void)
{
    u8 buf[0x10];
    Ovl09632State_20a8 *s = D_01B096A0;
    SubObjD80 *d = &s->subD80;

    effect_screen_fade_gray_start(d, 1, 0, 0.0f, 0.3f);
    d->f0C = 0.0f;
    d->f1C = 1.0f;
    particle_mgr_free(D_01B09558, &s->sub980);
    s->sub130.trans.f[1] = s->vecC10[1];
    s->sub000.trans.f[1] = s->vecC10[1];
    effect_get_saved_back_color(buf);
    yiSetBackColor(buf);
}

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    Ovl09632State_20a8 *s = D_01B096A0;
    P8PObj *m;

    s->wE14--;
    if (s->wE14 > 0) {
        return;
    }
    s->wE14 = 100;
    m = particle_obj_pool_alloc();
    if (m == 0) {
        return;
    }
    particle_mgr_start(D_01B09558, m, 1, 0, 0, 0, 0.01f);
    copy_vec(s->vecC10, m->trans.f);
    m->rot.v.y = s->fE08;

    m = particle_obj_pool_alloc();
    if (m == 0) {
        return;
    }
    particle_mgr_start(D_01B09558, m, 0, 0, 0, 0, 0.02f);
    copy_vec(s->vecC10, m->trans.f);
    m->rot.v.y = s->fE08;
}

void yojimbo_summon_petals_loop_start(void)
{
    Ovl09632State_20a8 *s = D_01B096A0;
    P8Task *t;

    s->wE14 = 1;
    t = effect_task_alloc(yojimbo_summon_petals_loop_task);
    t->group = 1;
    effect_task_enqueue(t);
    s->taskE00 = t;
}

void yojimbo_summon_petals_loop_stop(void)
{
    Ovl09632State_20a8 *s = D_01B096A0;

    if (s->taskE00 != 0) {
        effect_task_free(s->taskE00);
        s->taskE00 = 0;
    }
}

void dark_yojimbo_summon_gate_show_raised(void)
{
    Ovl09632State_20a8 *s = D_01B096A0;

    effect_target_set_org_mtx(1, s->subB10);
    copy_vec(s->vecBD0, s->vecBF0);
    copy_vec(s->vecBE0, s->vecC00);
    effect_target_make_scale_rot_mtx(1, s->subB10, s->vecBF0);
    s->vecC00[1] -= 5.0f;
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
    Ovl09632State_20a8 *s = D_01B096A0;

    v0[0] = 0.0f;
    v0[1] = s->fE08;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    v1[0] = -20.0f;
    v1[1] = 0.0f;
    v1[2] = -10.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s->vecBE0, v1);
}
