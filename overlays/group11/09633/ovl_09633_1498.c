#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern EffectTargetTable g_targets;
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
extern MagusWork *g_scene_work;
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
extern void effect_target_set_org_mtx(s32, P8Mtx *);
extern void effect_target_make_scale_rot_mtx(s32, P8Mtx *, float *);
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
extern void mtx_scale_xyz(P8Mtx *, float);
extern void effect_target_set_org_mtx_scale(s32, float);
extern void effect_screen_fade_gray_start(P8Fade *, s32, s32, float, float);
extern void effect_color_flash_start(ColorTrack *, s32);

void dark_magus_summon_script_task(P8Task *a0);
void magus_summon_particles_task(P8Task *);
void dark_magus_summon_work_init(void);
void magus_summon_camera_init(void);
void magus_summon_cleanup(void);

s32 dark_magus_summon_scene_init(void)
{
    u8 *p;
    EffectTargetTable *targets;
    s32 id;
    P8PppMgr *mgr;
    P8Task *t;

    op_oef2_set2(g_tex_se_oef2_data);
    p = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = (MagusWork *)(p + 0x1A0000);

    targets = &g_targets;
    id = effect_target_get_chr_id(-1);
    targets->ids[1] = --id;
    targets->handles[id] = (uptr)MsGetChrHandle(id);
    targets->ids[2] = --id;
    targets->handles[id] = (uptr)MsGetChrHandle(id);
    targets->count = 3;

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
    MagusWork *w = g_scene_work;
    s32 r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(w->transforms[0].r[3].f, w->poses[0].position);
        copy_vec(w->transforms[1].r[3].f, w->poses[1].position);
        copy_vec(w->transforms[2].r[3].f, w->poses[2].position);
        copy_vec(w->transforms[3].r[3].f, w->poses[3].position);
        copy_vec(w->transforms[4].r[3].f, w->poses[4].position);
        copy_vec(w->transforms[5].r[3].f, w->poses[5].position);
        effect_motion_seq_update(&g_unused_motion_seq);
        effect_motion_seq_update(&g_left_sister_motion_seq);
        effect_motion_seq_update(&g_center_sister_motion_seq);
        effect_motion_seq_update(&g_right_sister_motion_seq);
        effect_camera_update_all();
    } else {
        w->finished = 1;
        magus_summon_cleanup();
        effect_task_free(a0);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    MagusWork *w = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void dark_magus_summon_work_init(void)
{
    float v00[4];
    float v10[4];
    MagusWork *w;
    float *p10;

    w = g_scene_work;
    effect_target_get_pos(-1, v00, 0);
    copy_vec(w->origin, v00);
    v10[0] = 0.0f;
    v10[1] = effect_target_get_yaw(-1);
    {
        float *dst = w->poses[0].rotation;
        v10[2] = 0.0f;
        v10[3] = 0.0f;
        p10 = v10;
        copy_vec(dst, p10);
    }
    copy_vec(w->poses[0].position, v00);
    effect_target_set_org_mtx(-1, &w->transforms[0]);
    effect_target_make_scale_rot_mtx(-1, &w->transforms[0], p10);
    copy_vec(w->transforms[0].r[3].f, w->poses[0].position);

    copy_vec(w->poses[1].rotation, p10);
    copy_vec(w->poses[1].position, v00);
    effect_target_set_org_mtx(1, &w->transforms[1]);
    effect_target_make_scale_rot_mtx(1, &w->transforms[1], p10);
    copy_vec(w->transforms[1].r[3].f, w->poses[1].position);

    copy_vec(w->poses[2].rotation, p10);
    copy_vec(w->poses[2].position, v00);
    effect_target_set_org_mtx(2, &w->transforms[2]);
    effect_target_make_scale_rot_mtx(2, &w->transforms[2], p10);
    copy_vec(w->transforms[2].r[3].f, w->poses[2].position);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->finished = 0;
    w->heading = v10[1];
    g_unused_motion_seq_done = 1;
    g_left_sister_motion_seq_done = 1;
    g_center_sister_motion_seq_done = 1;
    g_right_sister_motion_seq_done = 1;
}

void magus_summon_camera_init(void)
{
    MagusWork *w = g_scene_work;
    EffectCamera *m;

    effect_camera_init(0);
    m = effect_camera_get_slot(0);
    m->useTransform = 1;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, w->heading);
    copy_vec(m->transform.m[3], w->poses[0].position);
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
    MagusWork *w = g_scene_work;
    EffectTargetTable *targets = &g_targets;
    void *p;

    p = effect_chr_alloc_with_mgrp(0x301A);
    targets->handles[0x20] = (uptr)p;
    targets->ids[3] = 0x20;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301B);
    targets->handles[0x21] = (uptr)p;
    targets->ids[4] = 0x21;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301C);
    targets->handles[0x22] = (uptr)p;
    targets->ids[5] = 0x22;
    Ch_EnClip(p, 0);

    {
        s32 tmp = targets->count;
        targets->count = tmp + 3;
    }

    effect_target_set_org_mtx(3, &w->transforms[3]);
    copy_vec(w->poses[3].rotation, w->poses[0].rotation);
    copy_vec(w->poses[3].position, w->poses[0].position);
    w->poses[3].position[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(3, &w->transforms[3], w->poses[3].rotation);
    mtx_scale_xyz(&w->transforms[3], 0.0f);
    effect_target_set_org_mtx_scale(3, 0.0001f);

    effect_target_set_org_mtx(4, &w->transforms[4]);
    copy_vec(w->poses[4].rotation, w->poses[1].rotation);
    copy_vec(w->poses[4].position, w->poses[1].position);
    w->poses[4].position[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(4, &w->transforms[4], w->poses[4].rotation);
    mtx_scale_xyz(&w->transforms[4], 0.0f);
    effect_target_set_org_mtx_scale(4, 0.0001f);

    effect_target_set_org_mtx(5, &w->transforms[5]);
    copy_vec(w->poses[5].rotation, w->poses[2].rotation);
    copy_vec(w->poses[5].position, w->poses[2].position);
    w->poses[5].position[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(5, &w->transforms[5], w->poses[5].rotation);
    mtx_scale_xyz(&w->transforms[5], 0.0f);
    effect_target_set_org_mtx_scale(5, 0.0001f);
}

void dark_magus_summon_brighten_flash(void)
{
    MagusWork *w = g_scene_work;
    ColorTrack *a;

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 1.2f);
    a = &w->flashes[0];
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
    MagusWork *w = g_scene_work;
    ColorTrack *a = &w->flashes[0];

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

    a = &w->flashes[1];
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
