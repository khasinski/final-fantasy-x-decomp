#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "color_track.h"
#include "p8_types.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0x4];
    s32 w04;
    u8 pad08[0xD];
    u8 b15;
    u8 b16;
    u8 b17;
    u8 b18;
    u8 b19;
    u8 pad1A[0x2A];
    /* DEBT(TYPE): alias-set-0 union keeps arr44[id] store ordered before w04 = 3. */
    union { void *p; s32 i; } arr44[0x20];
    void *pC4;
    void *pC8;
    void *pCC;
} ObjF98;

typedef struct {
    u8 pad00[0x17C0];
    u8 m17C0[0x30];
    float v17F0[4];
    u8 m1800[0x30];
    float v1830[4];
    u8 m1840[0x30];
    float v1870[4];
    u8 m1880[0x30];
    float v18B0[4];
    u8 m18C0[0x30];
    float v18F0[4];
    u8 m1900[0x30];
    float v1930[4];
    float v1940[4];
    float v1950[4];
    float v1960[4];
    float v1970[4];
    float v1980[4];
    float v1990[4];
    float v19A0[4];
    float v19B0[4];
    float v19C0[4];
    float v19D0[4];
    float v19E0[4];
    float v19F0[4];
    float v1A00[4];
    u8 pad1A10[0x60];
    ColorTrack objA[2];
    u8 b1BB0[0x40];
    u8 pad1BF0[0x680];
    float f2270;
    u8 pad2274[0x18];
    s32 w228C;
} Work9633;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern ObjF98 g_targets;
extern u8 *g_shape_packet_ptr;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_unused_motion_seq;
extern s32 g_unused_motion_seq_done;
extern P8Motion g_left_sister_motion_seq;
extern s32 g_left_sister_motion_seq_done;
extern P8Motion g_center_sister_motion_seq;
extern s32 g_center_sister_motion_seq_done;
extern P8Motion g_right_sister_motion_seq;
extern s32 g_right_sister_motion_seq_done;
extern Work9633 *g_scene_work;
extern u8 *g_shape_packet_buf;

extern s32 effect_target_get_chr_id(s32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, s32);
extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void effect_task_free(void *);
extern s32 particle_mgr_update(void *, void *);
extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_visible_appear(s32, s32);
extern void effect_target_set_visible(s32, s32);
extern void effect_camera_init(s32);
extern EffectCamera *effect_camera_get_slot(s32);
extern void *effect_target_get_handle(s32);
extern void effect_chr_dispose_with_mgrp(s32);
extern void effect_set_map_render(s32);
extern void effect_camera_free(void);
extern void effect_chr_load_start(s32);
extern void *effect_chr_alloc_with_mgrp(s32);
extern void mtx_scale_xyz(void *, float);
extern void effect_target_set_org_mtx_scale(s32, float);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);
extern void effect_color_flash_start(void *, s32);

void dark_magus_summon_script_task(P8Task *a0);
void magus_summon_particles_task(P8Task *);
void dark_magus_summon_work_init(void);
void magus_summon_camera_init(void);
void magus_summon_cleanup(void);

s32 dark_magus_summon_scene_init(void)
{
    u8 *p;
    ObjF98 *f98;
    s32 id;
    P8PppMgr *mgr;
    P8Task *t;

    op_oef2_set2(g_tex_se_oef2_data);
    p = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = (Work9633 *)(p + 0x1A0000);

    f98 = &g_targets;
    id = effect_target_get_chr_id(-1);
    f98->b15 = --id;
    f98->arr44[id].p = MsGetChrHandle(id);
    f98->b16 = --id;
    f98->arr44[id].p = MsGetChrHandle(id);
    f98->w04 = 3;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, p, 0x40000);
    dark_magus_summon_work_init();
    magus_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);

    t = effect_task_alloc(dark_magus_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);

    animated_particle_pool_init(p + 0x180000, 0x400);

    t = effect_task_alloc(magus_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void dark_magus_summon_script_task(P8Task *a0)
{
    Work9633 *w = g_scene_work;
    s32 r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(w->v17F0, w->v1950);
        copy_vec(w->v1830, w->v1970);
        copy_vec(w->v1870, w->v1990);
        copy_vec(w->v18B0, w->v19B0);
        copy_vec(w->v18F0, w->v19D0);
        copy_vec(w->v1930, w->v19F0);
        effect_motion_seq_update(&g_unused_motion_seq);
        effect_motion_seq_update(&g_left_sister_motion_seq);
        effect_motion_seq_update(&g_center_sister_motion_seq);
        effect_motion_seq_update(&g_right_sister_motion_seq);
        effect_camera_update_all();
    } else {
        w->w228C = 1;
        magus_summon_cleanup();
        effect_task_free(a0);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    Work9633 *w = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->w228C == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void dark_magus_summon_work_init(void)
{
    float v00[4];
    float v10[4];
    Work9633 *w;
    float *p10;

    w = g_scene_work;
    effect_target_get_pos(-1, v00, 0);
    copy_vec(w->v1A00, v00);
    v10[0] = 0.0f;
    v10[1] = effect_target_get_yaw(-1);
    {
        float *dst = w->v1940;
        v10[2] = 0.0f;
        v10[3] = 0.0f;
        p10 = v10;
        copy_vec(dst, p10);
    }
    copy_vec(w->v1950, v00);
    effect_target_set_org_mtx(-1, w->m17C0);
    effect_target_make_scale_rot_mtx(-1, w->m17C0, p10);
    copy_vec(w->v17F0, w->v1950);

    copy_vec(w->v1960, p10);
    copy_vec(w->v1970, v00);
    effect_target_set_org_mtx(1, w->m1800);
    effect_target_make_scale_rot_mtx(1, w->m1800, p10);
    copy_vec(w->v1830, w->v1970);

    copy_vec(w->v1980, p10);
    copy_vec(w->v1990, v00);
    effect_target_set_org_mtx(2, w->m1840);
    effect_target_make_scale_rot_mtx(2, w->m1840, p10);
    copy_vec(w->v1870, w->v1990);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->w228C = 0;
    w->f2270 = v10[1];
    g_unused_motion_seq_done = 1;
    g_left_sister_motion_seq_done = 1;
    g_center_sister_motion_seq_done = 1;
    g_right_sister_motion_seq_done = 1;
}

void magus_summon_camera_init(void)
{
    Work9633 *w = g_scene_work;
    EffectCamera *m;

    effect_camera_init(0);
    m = effect_camera_get_slot(0);
    m->useTransform = 1;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, w->f2270);
    copy_vec(m->transform.m[3], w->v1950);
}

void magus_summon_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(3));
    Ch_Dispose(effect_target_get_handle(4));
    Ch_Dispose(effect_target_get_handle(5));
    effect_chr_dispose_with_mgrp(0x301A);
    effect_chr_dispose_with_mgrp(0x301B);
    effect_chr_dispose_with_mgrp(0x301C);
    effect_set_map_render(1);
    effect_camera_free();
}

void magus_summon_load_sisters(void)
{
    effect_chr_load_start(0x301A);
    effect_chr_load_start(0x301B);
    effect_chr_load_start(0x301C);
}

void magus_summon_spawn_sisters_hidden(void)
{
    Work9633 *w = g_scene_work;
    ObjF98 *f98 = &g_targets;
    void *p;

    p = effect_chr_alloc_with_mgrp(0x301A);
    f98->pC4 = p;
    f98->b17 = 0x20;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301B);
    f98->pC8 = p;
    f98->b18 = 0x21;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301C);
    f98->pCC = p;
    f98->b19 = 0x22;
    Ch_EnClip(p, 0);

    {
        s32 tmp = f98->w04;
        f98->w04 = tmp + 3;
    }

    effect_target_set_org_mtx(3, w->m1880);
    copy_vec(w->v19A0, w->v1940);
    copy_vec(w->v19B0, w->v1950);
    w->v19B0[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(3, w->m1880, w->v19A0);
    mtx_scale_xyz(w->m1880, 0.0f);
    effect_target_set_org_mtx_scale(3, 0.0001f);

    effect_target_set_org_mtx(4, w->m18C0);
    copy_vec(w->v19C0, w->v1960);
    copy_vec(w->v19D0, w->v1970);
    w->v19D0[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(4, w->m18C0, w->v19C0);
    mtx_scale_xyz(w->m18C0, 0.0f);
    effect_target_set_org_mtx_scale(4, 0.0001f);

    effect_target_set_org_mtx(5, w->m1900);
    copy_vec(w->v19E0, w->v1980);
    copy_vec(w->v19F0, w->v1990);
    w->v19F0[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(5, w->m1900, w->v19E0);
    mtx_scale_xyz(w->m1900, 0.0f);
    effect_target_set_org_mtx_scale(5, 0.0001f);
}

void dark_magus_summon_brighten_flash(void)
{
    Work9633 *w = g_scene_work;
    ColorTrack *a;

    effect_screen_fade_gray_start(w->b1BB0, 1, 0, 1.0f, 1.2f);
    a = &w->objA[0];
    a->start[2] = 0xFF;
    a->start[1] = 0xFF;
    a->start[0] = 0xFF;
    a->start[3] = 0x80;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->delay = 0;
    a->blend = 0x48;
    a->fix = 0;
    effect_color_flash_start(a, 0x4B);
}

void magus_summon_flash_white_short(void)
{
    Work9633 *w = g_scene_work;
    ColorTrack *a = &w->objA[0];

    a->end[2] = 0xFF;
    a->end[1] = 0xFF;
    a->end[0] = 0xFF;
    a->end[3] = 0x80;
    a->blend = 0x48;
    a->start[3] = 0;
    a->start[2] = 0;
    a->start[1] = 0;
    a->start[0] = 0;
    a->delay = 0;
    a->fix = 0;
    effect_color_flash_start(a, 0x14);
    a->hold = 1;

    a = &w->objA[1];
    a->start[2] = 0xFF;
    a->start[1] = 0xFF;
    a->start[0] = 0xFF;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    a->delay = 0x15;
    effect_color_flash_start(a, 0x1E);
}

void magus_summon_set_back_color(s32 a0, s32 a1, s32 a2)
{
    s32 buf[4];
    buf[0] = a0;
    buf[1] = a1;
    buf[2] = a2;
    buf[3] = 0x80;
    yiSetBackColor(buf);
}
