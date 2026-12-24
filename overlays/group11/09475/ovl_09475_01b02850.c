#include "triangle_scene.h"
#include "externs.h"

typedef unsigned long u64;

typedef struct {
    u8 pad00[0x4];
    s32 unk04;
    u8 pad08[0xD];
    u8 slots[4];
    u8 pad19[0xAB];
    s32 ids[4];
} SceneResources;

extern SceneResources g_targets;

extern int Ch_EnClip(s32, s32);
struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern void sceVu0UnitMatrix(float (*)[4]);
extern void sceVu0RotMatrixY(float (*)[4], float (*)[4], float);
extern void effect_gs_set_test_tex1_zbuf_clamp_nowait(void);
extern void effect_gs_restore_test_zbuf(void);
extern void kozuka_draw_env_mesh(struct Chr *, MdcHdr *, Matrix, float (*)[4], u64, s32);
extern void kozuka_capture_props_mdc(void);
extern void kozuka_choose_hit_triangles(void);
extern void *effect_target_get_handle(s32);
extern void effect_target_get_root_mtx(s32, void *);
extern void effect_target_set_hide_effect(s32, s32);
extern void effect_target_set_org_mtx(s32, void *);
extern s32 effect_chr_alloc_with_mgrp(s32);
extern void func_01B05078(float (*)[4], float (*)[4]);
extern void func_01B05228(float (*)[4]);
extern void func_01B05258(float (*)[4]);

static inline void add_angle(float *p, float d) {
    float ang = *p + d;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
}

void kozuka_draw_glint_task(SceneTask *task) {
    float mat[4][4];
    TriangleScene *work = g_scene;
    struct Chr *p;
    u64 val;
    float ang;

    effect_gs_set_test_tex1_zbuf_clamp_nowait();
    p = effect_target_get_handle(1);
    val = *(u64 *)op_oef2_a_get(&g_effect_oef2_data, 2, 5);
    add_angle(&work->angle, 0.062831856f);

    sceVu0UnitMatrix(mat);
    ang = effect_target_get_yaw(-1) + 3.1415927f + work->angle;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    sceVu0RotMatrixY(mat, mat, ang);
    kozuka_draw_env_mesh(p, g_caster_prop_mdc, work->model, mat, val, 0x80);
    effect_gs_restore_test_zbuf();
}

void kozuka_alloc_props_start(void) {
    SceneResources *tbl = &g_targets;
    TriangleScene *work;
    s32 id;

    id = effect_chr_alloc_with_mgrp(0x3019);
    tbl->ids[0] = id;
    tbl->slots[0] = 0x20;
    Ch_EnClip(id, 0);

    id = effect_chr_alloc_with_mgrp(0x301F);
    tbl->ids[1] = id;
    tbl->slots[1] = 0x21;
    Ch_EnClip(id, 0);

    id = effect_chr_alloc_with_mgrp(0x301F);
    tbl->ids[2] = id;
    tbl->slots[2] = 0x22;
    Ch_EnClip(id, 0);

    id = effect_chr_alloc_with_mgrp(0x301F);
    tbl->ids[3] = id;
    tbl->slots[3] = 0x23;
    Ch_EnClip(id, 0);

    {
        s32 five = 5;
        tbl->unk04 = five;
    }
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
