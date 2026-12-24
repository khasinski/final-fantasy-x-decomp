#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "../../magus_scene.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    MagusParticles particles;
    P8Mtx transforms[7];        /* 0x17C0 in the order of poses */
    MagusPose poses[7];         /* 0x1980 0: summoner, 1 to 3: targets -1, 1 and 2 (places of the left, center and right
                                 * sister), 4 to 6: the models of the sisters */
    float origin[4];            /* 0x1A60 */
    MagusVec glideFrom[3];      /* 0x1A70 left, center, right */
    MagusVec glideTo[3];        /* 0x1AA0 */
    ColorTrack flashes[2];      /* 0x1AD0 */
    P8Fade fades[2];            /* 0x1C10 0: change at once, 1: change over time */
    u8 pad1C90[0x70];
    ScreenProjection blurs[3];  /* 0x1D00 one per revealed sister */
    u8 pad20C0[0x230];
    float heading;              /* 0x22F0 */
    u8 pad22F4[0xC];
    s32 glideFrames[3];         /* 0x2300 frames left */
    s32 finished;               /* 0x230C the script has ended */
} MagusWork;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern float g_sister_glide_frames[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern EffectTargetTable g_targets;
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
extern MagusWork *g_scene_work;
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
extern void *effect_chr_alloc_with_mgrp(s32);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void mtx_scale_xyz(P8Mtx *, float);
extern void effect_target_set_org_mtx_scale(s32, float);
extern void effect_screen_fade_gray_start(P8Fade *, s32, s32, float, float);
extern void particle_mgr_free(void *, void *);
extern s32 particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_zoom_blur_start(ScreenProjection *, s32);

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
    EffectTargetTable *targets;
    s32 id;
    P8PppMgr *mgr;
    P8Task *t;

    op_oef2_set2(g_sound_oef2_data);
    p = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = (MagusWork *)(p + 0x1A0000);

    targets = &g_targets;
    id = effect_target_get_chr_id(-1);
    targets->ids[1] = ++id;
    targets->handles[id] = (uptr)MsGetChrHandle(id);
    targets->ids[2] = ++id;
    targets->handles[id] = (uptr)MsGetChrHandle(id);
    targets->count = 3;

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
        copy_vec(w->transforms[6].r[3].f, w->poses[6].position);
        effect_motion_seq_update(&g_summoner_motion_seq);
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

void magus_summon_work_init(void)
{
    float v00[4];
    float v10[4];
    MagusWork *w;
    float *p10;

    w = g_scene_work;
    effect_target_get_pos(0, v00, 0);
    copy_vec(w->origin, v00);
    v10[0] = 0.0f;
    v10[1] = effect_target_get_yaw(0);
    {
        float *dst = w->poses[0].rotation;
        v10[2] = 0.0f;
        v10[3] = 0.0f;
        p10 = v10;
        copy_vec(dst, p10);
    }
    copy_vec(w->poses[0].position, v00);
    effect_target_set_org_mtx(0, &w->transforms[0]);
    effect_target_make_scale_rot_mtx(0, &w->transforms[0], p10);
    copy_vec(w->transforms[0].r[3].f, w->poses[0].position);

    copy_vec(w->poses[1].rotation, p10);
    copy_vec(w->poses[1].position, v00);
    effect_target_set_org_mtx(-1, &w->transforms[1]);
    effect_target_make_scale_rot_mtx(-1, &w->transforms[1], p10);
    copy_vec(w->transforms[1].r[3].f, w->poses[1].position);

    copy_vec(w->poses[2].rotation, p10);
    copy_vec(w->poses[2].position, v00);
    effect_target_set_org_mtx(1, &w->transforms[2]);
    effect_target_make_scale_rot_mtx(1, &w->transforms[2], p10);
    copy_vec(w->transforms[2].r[3].f, w->poses[2].position);

    copy_vec(w->poses[3].rotation, p10);
    copy_vec(w->poses[3].position, v00);
    effect_target_set_org_mtx(2, &w->transforms[3]);
    effect_target_make_scale_rot_mtx(2, &w->transforms[3], p10);
    copy_vec(w->transforms[3].r[3].f, w->poses[3].position);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->finished = 0;
    w->heading = v10[1];
    g_summoner_motion_seq_done = 1;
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

void magus_summon_spawn_sisters_ready(void)
{
    float v00[4];
    float v10[4];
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

    targets->count += 3;

    v00[0] = 0.0f;
    v00[1] = w->heading;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->poses[1].position, w->origin);
    v10[0] = -16.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->poses[1].position, v10);

    copy_vec(w->poses[2].position, w->origin);
    v10[0] = 0.0f;
    v10[2] = 15.5f;
    vec3_add_rotated_offset(v00, w->poses[2].position, v10);

    copy_vec(w->poses[3].position, w->origin);
    v10[0] = 16.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->poses[3].position, v10);

    effect_target_set_org_mtx(3, &w->transforms[4]);
    copy_vec(w->poses[4].rotation, w->poses[1].rotation);
    {
        float *d = w->poses[4].position;
        copy_vec(d, w->poses[1].position);
    }
    w->poses[4].position[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(3, &w->transforms[4], w->poses[4].rotation);
    mtx_scale_xyz(&w->transforms[4], 2.2f);
    effect_target_set_org_mtx_scale(3, 2.2f);

    effect_target_set_org_mtx(4, &w->transforms[5]);
    copy_vec(w->poses[5].rotation, w->poses[2].rotation);
    {
        float *d = w->poses[5].position;
        copy_vec(d, w->poses[2].position);
    }
    w->poses[5].position[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(4, &w->transforms[5], w->poses[5].rotation);
    mtx_scale_xyz(&w->transforms[5], 2.0f);
    effect_target_set_org_mtx_scale(4, 2.0f);

    effect_target_set_org_mtx(5, &w->transforms[6]);
    copy_vec(w->poses[6].rotation, w->poses[3].rotation);
    {
        float *d = w->poses[6].position;
        copy_vec(d, w->poses[3].position);
    }
    w->poses[6].position[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(5, &w->transforms[6], w->poses[6].rotation);
    mtx_scale_xyz(&w->transforms[6], 2.0f);
    effect_target_set_org_mtx_scale(5, 2.0f);
}

void magus_summon_short_dim_focus(void)
{
    MagusWork *w = g_scene_work;
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
}

void magus_summon_reveal_sister_center(void)
{
    MagusWork *w = g_scene_work;
    P8PppMgr *mgr = &g_particle_mgr;
    ParticlePoseView *s;
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_free(mgr, &w->particles.poses[5]);
    particle_mgr_free(mgr, &w->particles.poses[8]);
    particle_mgr_free(mgr, &w->particles.poses[7]);
    particle_mgr_free(mgr, &w->particles.poses[6]);

    s = &w->particles.poses[1];
    particle_mgr_start(mgr, s, 1, 6, 0, 0, 0.01f);
    copy_vec(s->translation, w->poses[2].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 12.0f;

    a = &w->flashes[0];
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

    b = &w->blurs[0];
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

    effect_screen_fade_gray_start(&w->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s = &w->particles.poses[2];
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_start(&g_particle_mgr, s, 2, 6, 0, 0, 0.012f);
    copy_vec(s->translation, w->poses[1].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 10.0f;

    a = &w->flashes[0];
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

    b = &w->blurs[1];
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

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&w->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s = &w->particles.poses[3];
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_start(&g_particle_mgr, s, 3, 6, 0, 0, 0.008f);
    copy_vec(s->translation, w->poses[3].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 6.0f;

    a = &w->flashes[0];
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

    b = &w->blurs[2];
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

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&w->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float v00[4];
    float v10[4];
    MagusWork *w = g_scene_work;
    ParticlePoseView *s = &w->particles.poses[0];
    ColorTrack *a;

    particle_mgr_start(&g_particle_mgr, s, 0, 0, 0, 0, 0.01f);
    copy_vec(s->translation, w->origin);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

    a = &w->flashes[1];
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
    v00[1] = w->heading;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->poses[1].position, w->origin);
    v10[0] = -8.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->poses[1].position, v10);

    copy_vec(w->poses[2].position, w->origin);
    v10[0] = 0.0f;
    v10[2] = 13.0f;
    vec3_add_rotated_offset(v00, w->poses[2].position, v10);

    copy_vec(w->poses[3].position, w->origin);
    v10[0] = 8.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->poses[3].position, v10);
}

void magus_summon_start_glide_in(void)
{
    float v00[4];
    float v10[4];
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;

    v00[0] = 0.0f;
    v00[1] = w->heading;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(&w->glideFrom[0], w->poses[1].position);
    copy_vec(&w->glideTo[0], w->origin);
    v10[0] = -16.5f;
    v10[2] = -20.0f;
    vec3_add_rotated_offset(v00, &w->glideTo[0].x, v10);

    copy_vec(&w->glideFrom[1], w->poses[2].position);
    copy_vec(&w->glideTo[1], w->origin);
    v10[0] = 0.0f;
    v10[2] = -25.0f;
    vec3_add_rotated_offset(v00, &w->glideTo[1].x, v10);

    copy_vec(&w->glideFrom[2], w->poses[3].position);
    copy_vec(&w->glideTo[2], w->origin);
    v10[0] = 16.5f;
    v10[2] = -20.0f;
    vec3_add_rotated_offset(v00, &w->glideTo[2].x, v10);

    w->glideFrames[0] = 0x43;
    w->glideFrames[1] = 0x1C;
    w->glideFrames[2] = 0x23;

    s = &w->particles.poses[17];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x13, 0, 0, 0.015f);
    copy_vec(s->translation, &w->glideTo[0].x);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

    s = &w->particles.poses[18];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x1B, 0, 0, 0.015f);
    copy_vec(s->translation, &w->glideTo[1].x);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    MagusVec v[3];
    MagusWork *w = g_scene_work;
    int i;

    for (i = 0; i < 3; i++) {
        float t, u;

        if (w->glideFrames[i] > 0) {
            w->glideFrames[i]--;
        }
        t = (float)w->glideFrames[i] / g_sister_glide_frames[i];
        u = 1.0f - t;
        v[i].x = w->glideTo[i].x * u + w->glideFrom[i].x * t;
        v[i].y = w->glideTo[i].y;
        v[i].z = w->glideTo[i].z * u + w->glideFrom[i].z * t;
        v[i].w = 1.0f;
    }

    copy_vec(w->poses[1].position, &v[0]);
    copy_vec(w->poses[2].position, &v[1]);
    copy_vec(w->poses[3].position, &v[2]);
}
