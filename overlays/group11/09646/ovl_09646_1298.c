#include "p8_motion.h"
#include "effect_script.h"
#include "screen_projection.h"
#include "effect_camera.h"
#include "color_track.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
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
} ObjD78;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float pos[4];
    u8 padE0[0x50];
} Sub130_09646_1298;

typedef struct {
    Sub130_09646_1298 sub[12];       /* 0x000..0xE40 */
    u8 padE40[0x5F0];
    Sub130_09646_1298 sub2[2];       /* 0x1430..0x1690 */
    u8 pad1690[0x130];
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
    u8 m1940[0x30];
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
    float v1A10[4];
    float v1A20[4];
    float v1A30[4];
    float v1A40[4];
    float v1A50[4];
    float v1A60[4];
    float v1A70[3][4];
    float v1AA0[3][4];
    ColorTrack objA[2];         /* 0x1AD0, 0x1B70 */
    u8 b1C10[0x40];
    u8 b1C50[0xB0];
    ScreenProjection objB[3];         /* 0x1D00, 0x1E40, 0x1F80 */
    u8 pad20C0[0x230];
    float f22F0;          /* 0x22F0 */
    u8 pad22F4[0xC];
    s32 timer[3];         /* 0x2300 */
    s32 w230C;            /* 0x230C */
} Work9646;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern float g_sister_glide_frames[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern ObjD78 g_targets;
extern u8 *g_shape_packet_ptr;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_summoner_motion_seq;
extern s32 g_summoner_motion_seq_done;
extern P8Motion g_left_sister_motion_seq;
extern s32 g_left_sister_motion_seq_done;
extern P8Motion g_center_sister_motion_seq;
extern s32 g_center_sister_motion_seq_done;
extern P8Motion g_right_sister_motion_seq;
extern s32 g_right_sister_motion_seq_done;
extern Work9646 *g_scene_work;
extern u8 *g_shape_packet_buf;

extern void effect_chr_load_start(s32);
extern s32 effect_chr_load_poll(s32);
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
extern void *effect_chr_alloc_with_mgrp(s32);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void mtx_scale_xyz(void *, float);
extern void effect_target_set_org_mtx_scale(s32, float);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);
extern void particle_mgr_free(void *, void *);
extern s32 particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_color_flash_start(void *, s32);
extern void effect_zoom_blur_start(void *, s32);

void magus_summon_script_task(P8Task *a0);
void magus_summon_particles_task(P8Task *);
void magus_summon_work_init(void);
void magus_summon_camera_init(void);
void magus_summon_cleanup(void);

void magus_summon_load_sisters(void)
{
    effect_chr_load_start(0x301A);
    effect_chr_load_start(0x301B);
    effect_chr_load_start(0x301C);
}

s32 magus_summon_poll_sisters_loaded(void)
{
    s32 r1 = effect_chr_load_poll(0x301A);
    if (r1 != 1) {
        return 0;
    }
    {
        s32 r2 = effect_chr_load_poll(0x301B);
        if (r2 != 1) {
            return 0;
        }
        if (effect_chr_load_poll(0x301C) != 1) {
            r2 = 0;
        }
        return r2;
    }
}

s32 magus_summon_scene_init(void)
{
    u8 *p;
    ObjD78 *d78;
    s32 id;
    P8PppMgr *mgr;
    P8Task *t;

    op_oef2_set2(g_sound_oef2_data);
    p = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = (Work9646 *)(p + 0x1A0000);

    d78 = &g_targets;
    id = effect_target_get_chr_id(-1);
    d78->b15 = ++id;
    d78->arr44[id].p = MsGetChrHandle(id);
    d78->b16 = ++id;
    d78->arr44[id].p = MsGetChrHandle(id);
    d78->w04 = 3;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, p, 0x40000);
    magus_summon_work_init();
    magus_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);

    t = effect_task_alloc(magus_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);

    animated_particle_pool_init(p + 0x180000, 0x400);

    t = effect_task_alloc(magus_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void magus_summon_script_task(P8Task *a0)
{
    Work9646 *w = g_scene_work;
    s32 r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(w->v17F0, w->v1990);
        copy_vec(w->v1830, w->v19B0);
        copy_vec(w->v1870, w->v19D0);
        copy_vec(w->v18B0, w->v19F0);
        copy_vec(w->v18F0, w->v1A10);
        copy_vec(w->v1930, w->v1A30);
        copy_vec(w->v1970, w->v1A50);
        effect_motion_seq_update(&g_summoner_motion_seq);
        effect_motion_seq_update(&g_left_sister_motion_seq);
        effect_motion_seq_update(&g_center_sister_motion_seq);
        effect_motion_seq_update(&g_right_sister_motion_seq);
        effect_camera_update_all();
    } else {
        w->w230C = 1;
        magus_summon_cleanup();
        effect_task_free(a0);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    Work9646 *w = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->w230C == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void magus_summon_work_init(void)
{
    float v00[4];
    float v10[4];
    Work9646 *w;
    float *p10;

    w = g_scene_work;
    effect_target_get_pos(0, v00, 0);
    copy_vec(w->v1A60, v00);
    v10[0] = 0.0f;
    v10[1] = effect_target_get_yaw(0);
    {
        float *dst = w->v1980;
        v10[2] = 0.0f;
        v10[3] = 0.0f;
        p10 = v10;
        copy_vec(dst, p10);
    }
    copy_vec(w->v1990, v00);
    effect_target_set_org_mtx(0, w->m17C0);
    effect_target_make_scale_rot_mtx(0, w->m17C0, p10);
    copy_vec(w->v17F0, w->v1990);

    copy_vec(w->v19A0, p10);
    copy_vec(w->v19B0, v00);
    effect_target_set_org_mtx(-1, w->m1800);
    effect_target_make_scale_rot_mtx(-1, w->m1800, p10);
    copy_vec(w->v1830, w->v19B0);

    copy_vec(w->v19C0, p10);
    copy_vec(w->v19D0, v00);
    effect_target_set_org_mtx(1, w->m1840);
    effect_target_make_scale_rot_mtx(1, w->m1840, p10);
    copy_vec(w->v1870, w->v19D0);

    copy_vec(w->v19E0, p10);
    copy_vec(w->v19F0, v00);
    effect_target_set_org_mtx(2, w->m1880);
    effect_target_make_scale_rot_mtx(2, w->m1880, p10);
    copy_vec(w->v18B0, w->v19F0);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->w230C = 0;
    w->f22F0 = v10[1];
    g_summoner_motion_seq_done = 1;
    g_left_sister_motion_seq_done = 1;
    g_center_sister_motion_seq_done = 1;
    g_right_sister_motion_seq_done = 1;
}

void magus_summon_camera_init(void)
{
    Work9646 *w = g_scene_work;
    EffectCamera *m;

    effect_camera_init(0);
    m = effect_camera_get_slot(0);
    m->useTransform = 1;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, w->f22F0);
    copy_vec(m->transform.m[3], w->v1990);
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

void magus_summon_spawn_sisters_ready(void)
{
    float v00[4];
    float v10[4];
    Work9646 *w = g_scene_work;
    ObjD78 *d78 = &g_targets;
    void *p;

    p = effect_chr_alloc_with_mgrp(0x301A);
    d78->pC4 = p;
    d78->b17 = 0x20;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301B);
    d78->pC8 = p;
    d78->b18 = 0x21;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301C);
    d78->pCC = p;
    d78->b19 = 0x22;
    Ch_EnClip(p, 0);

    d78->w04 += 3;

    v00[0] = 0.0f;
    v00[1] = w->f22F0;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->v19B0, w->v1A60);
    v10[0] = -16.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->v19B0, v10);

    copy_vec(w->v19D0, w->v1A60);
    v10[0] = 0.0f;
    v10[2] = 15.5f;
    vec3_add_rotated_offset(v00, w->v19D0, v10);

    copy_vec(w->v19F0, w->v1A60);
    v10[0] = 16.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->v19F0, v10);

    effect_target_set_org_mtx(3, w->m18C0);
    copy_vec(w->v1A00, w->v19A0);
    {
        float *d = w->v1A10;
        copy_vec(d, w->v19B0);
    }
    w->v1A10[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(3, w->m18C0, w->v1A00);
    mtx_scale_xyz(w->m18C0, 2.2f);
    effect_target_set_org_mtx_scale(3, 2.2f);

    effect_target_set_org_mtx(4, w->m1900);
    copy_vec(w->v1A20, w->v19C0);
    {
        float *d = w->v1A30;
        copy_vec(d, w->v19D0);
    }
    w->v1A30[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(4, w->m1900, w->v1A20);
    mtx_scale_xyz(w->m1900, 2.0f);
    effect_target_set_org_mtx_scale(4, 2.0f);

    effect_target_set_org_mtx(5, w->m1940);
    copy_vec(w->v1A40, w->v19E0);
    {
        float *d = w->v1A50;
        copy_vec(d, w->v19F0);
    }
    w->v1A50[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(5, w->m1940, w->v1A40);
    mtx_scale_xyz(w->m1940, 2.0f);
    effect_target_set_org_mtx_scale(5, 2.0f);
}

void magus_summon_short_dim_focus(void)
{
    Work9646 *w = g_scene_work;
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(w->b1C10, 1, 0, 1.0f, 0.34f);
}

void magus_summon_reveal_sister_center(void)
{
    Work9646 *w = g_scene_work;
    P8PppMgr *mgr = &g_particle_mgr;
    Sub130_09646_1298 *s;
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_free(mgr, &w->sub[5]);
    particle_mgr_free(mgr, &w->sub[8]);
    particle_mgr_free(mgr, &w->sub[7]);
    particle_mgr_free(mgr, &w->sub[6]);

    s = &w->sub[1];
    particle_mgr_start(mgr, s, 1, 6, 0, 0, 0.01f);
    copy_vec(s->pos, w->v19D0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 12.0f;

    a = &w->objA[0];
    a->delay = 10;
    a->start[2] = 0x80;
    a->start[1] = 0x80;
    a->start[0] = 0x80;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    effect_color_flash_start(a, 10);

    b = &w->objB[0];
    b->rgba[0] = 0x80;
    b->rgba[1] = 0x80;
    b->rgba[2] = 0x80;
    b->rgba[3] = 0x40;
    b->mode = 4;
    b->params[0] = 0.02f;
    b->params[1] = 0.01f;
    b->target = 0;
    b->w110 = 0;
    b->params[2] = 0;
    effect_zoom_blur_start(b, 50);

    effect_screen_fade_gray_start(w->b1C50, 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    Work9646 *w = g_scene_work;
    Sub130_09646_1298 *s = &w->sub[2];
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_start(&g_particle_mgr, s, 2, 6, 0, 0, 0.012f);
    copy_vec(s->pos, w->v19B0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 10.0f;

    a = &w->objA[0];
    a->delay = 10;
    a->start[2] = 0x80;
    a->start[1] = 0x80;
    a->start[0] = 0x80;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    effect_color_flash_start(a, 10);

    b = &w->objB[1];
    b->rgba[0] = 0x80;
    b->rgba[1] = 0x80;
    b->rgba[2] = 0x80;
    b->rgba[3] = 0x40;
    b->mode = 4;
    b->params[0] = 0.02f;
    b->params[1] = 0.01f;
    b->target = 0;
    b->w110 = 0;
    b->params[2] = 0;
    effect_zoom_blur_start(b, 50);

    effect_screen_fade_gray_start(w->b1C10, 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(w->b1C50, 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    Work9646 *w = g_scene_work;
    Sub130_09646_1298 *s = &w->sub[3];
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_start(&g_particle_mgr, s, 3, 6, 0, 0, 0.008f);
    copy_vec(s->pos, w->v19F0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 6.0f;

    a = &w->objA[0];
    a->delay = 10;
    a->start[2] = 0x80;
    a->start[1] = 0x80;
    a->start[0] = 0x80;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    effect_color_flash_start(a, 10);

    b = &w->objB[2];
    b->rgba[0] = 0x80;
    b->rgba[1] = 0x80;
    b->rgba[2] = 0x80;
    b->rgba[3] = 0x40;
    b->mode = 4;
    b->params[0] = 0.02f;
    b->params[1] = 0.01f;
    b->target = 0;
    b->w110 = 0;
    b->params[2] = 0;
    effect_zoom_blur_start(b, 50);

    effect_screen_fade_gray_start(w->b1C10, 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(w->b1C50, 20, 10, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float v00[4];
    float v10[4];
    Work9646 *w = g_scene_work;
    ColorTrack *a;

    particle_mgr_start(&g_particle_mgr, &w->sub[0], 0, 0, 0, 0, 0.01f);
    copy_vec(w->sub[0].pos, w->v1A60);
    w->sub[0].fC4 = w->f22F0;
    w->sub[0].pos[1] -= 0.5f;

    a = &w->objA[1];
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
    effect_color_flash_start(a, 0x2D);

    v00[0] = 0.0f;
    v00[1] = w->f22F0;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->v19B0, w->v1A60);
    v10[0] = -8.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->v19B0, v10);

    copy_vec(w->v19D0, w->v1A60);
    v10[0] = 0.0f;
    v10[2] = 13.0f;
    vec3_add_rotated_offset(v00, w->v19D0, v10);

    copy_vec(w->v19F0, w->v1A60);
    v10[0] = 8.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->v19F0, v10);
}

void magus_summon_start_glide_in(void)
{
    float v00[4];
    float v10[4];
    Work9646 *w = g_scene_work;
    Sub130_09646_1298 *s;

    v00[0] = 0.0f;
    v00[1] = w->f22F0;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->v1A70[0], w->v19B0);
    copy_vec(w->v1AA0[0], w->v1A60);
    v10[0] = -16.5f;
    v10[2] = -20.0f;
    vec3_add_rotated_offset(v00, w->v1AA0[0], v10);

    copy_vec(w->v1A70[1], w->v19D0);
    copy_vec(w->v1AA0[1], w->v1A60);
    v10[0] = 0.0f;
    v10[2] = -25.0f;
    vec3_add_rotated_offset(v00, w->v1AA0[1], v10);

    copy_vec(w->v1A70[2], w->v19F0);
    copy_vec(w->v1AA0[2], w->v1A60);
    v10[0] = 16.5f;
    v10[2] = -20.0f;
    vec3_add_rotated_offset(v00, w->v1AA0[2], v10);

    w->timer[0] = 0x43;
    w->timer[1] = 0x1C;
    w->timer[2] = 0x23;

    s = &w->sub2[0];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x13, 0, 0, 0.015f);
    copy_vec(s->pos, w->v1AA0[0]);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;

    s = &w->sub2[1];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x1B, 0, 0, 0.015f);
    copy_vec(s->pos, w->v1AA0[1]);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    float v[3][4];
    Work9646 *w = g_scene_work;
    /* DEBT(REG): Keep dp in $4 to avoid an extra move. */
    register float *dp __asm__("$4") = g_sister_glide_frames;
    float *v1 = v[1];
    float *p19B0 = w->v19B0;
    float *p19D0 = w->v19D0;
    /* DEBT(REG): Keep p19F0 in $9 to avoid an extra move. */
    register float *p19F0 __asm__("$9") = w->v19F0;
    float *v2 = v[2];
    float (*vp)[4] = v;
    s32 i;
    s32 *tp = w->timer;

    for (i = 0; i < 3; i++) {
        float t;
        float u;
        if (*tp > 0) {
            (*tp)--;
        }
        t = (float)*tp / *dp;
        u = 1.0f - t;
        (*vp)[0] = w->v1AA0[0][0] * u + w->v1A70[0][0] * t;
        (*vp)[1] = w->v1AA0[0][1];
        (*vp)[2] = w->v1AA0[0][2] * u + w->v1A70[0][2] * t;
        (*vp)[3] = 1.0f;
        dp++;
        tp++;
        w = (Work9646 *)((u8 *)w + 0x10);
        vp++;
    }

    copy_vec(p19B0, v[0]);
    copy_vec(p19D0, v1);
    copy_vec(p19F0, v2);
}
