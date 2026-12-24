#include "triangle_scene.h"
#include "externs.h"
#include "ovl_resident.h"

typedef unsigned long u64;

extern P8Targets g_targets;

struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void effect_gs_set_test_tex1_zbuf_clamp_nowait(void);
extern void effect_gs_restore_test_zbuf(void);
extern void kozuka_draw_env_mesh(struct Chr *, MdcHdr *, Matrix, float (*)[4], u64, s32);
extern void kozuka_capture_props_mdc(void);
extern void kozuka_choose_hit_triangles(void);
extern void *effect_target_get_handle(s32);
extern void effect_target_get_root_mtx(s32, void *);
extern void effect_target_set_hide_effect(s32, s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void *effect_chr_alloc_with_mgrp(s32);

static inline void add_angle(float *angle, float delta) {
    float a = *angle + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *angle = a;
}

void kozuka_draw_glint_task(P8Task *task) {
    float mat[4][4];
    TriangleScene *work = g_scene;
    struct Chr *chr;
    u64 tex0;
    float angle;

    effect_gs_set_test_tex1_zbuf_clamp_nowait();
    chr = effect_target_get_handle(1);
    tex0 = *(u64 *)op_oef2_a_get(&g_effect_oef2_data, 2, 5);
    add_angle(&work->angle, 0.06283186f);

    sceVu0UnitMatrix(mat);
    angle = effect_target_get_yaw(-1) + 3.1415927f + work->angle;
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    sceVu0RotMatrixY(mat, mat, angle);
    kozuka_draw_env_mesh(chr, g_caster_prop_mdc, work->model, mat, tex0, 0x80);
    effect_gs_restore_test_zbuf();
}

void kozuka_alloc_props_start(void) {
    P8Targets *targets = &g_targets;
    TriangleScene *work;
    void *chr;

    chr = effect_chr_alloc_with_mgrp(0x3019);
    targets->handles[0x20] = (uptr)chr;
    targets->ids[1] = 0x20;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(0x301F);
    targets->handles[0x21] = (uptr)chr;
    targets->ids[2] = 0x21;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(0x301F);
    targets->handles[0x22] = (uptr)chr;
    targets->ids[3] = 0x22;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(0x301F);
    targets->handles[0x23] = (uptr)chr;
    targets->ids[4] = 0x23;
    Ch_EnClip(chr, 0);

    targets->count = 5;
    work = g_scene;
    effect_target_set_org_mtx(1, work->model);
    effect_target_get_root_mtx(-1, work->model);
    kozuka_capture_props_mdc();
    kozuka_choose_hit_triangles();
    effect_target_set_hide_effect(1, 1);
    work->angle = 0.0f;
    work->modelTask = effect_task_alloc(kozuka_draw_glint_task);
    effect_task_enqueue(work->modelTask);
}
