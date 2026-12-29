/* Effect 09646: a summoning scene for three characters, the caster and the two with the character ids just above it.
 * Two effect scripts drive it, one for the characters, one for camera and sound. One after the other the three are
 * shown, each first as a prop model (0x301A to 0x301C), then as the real character, with a flash, zoom blur and
 * particles. Then they stand by the first target and glide to their end places. The scene deals no damage. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/camera/effect_camera.h"
#include "group11/09555_magus_sisters_summon/magus_summon_work.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "scene_resources.h"
#include "shared/script/scene_scripts.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern float g_sister_glide_frames[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern EffectTargetTable g_targets;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8Motion g_summoner_motion_seq;
extern s32 g_summoner_motion_seq_done;
extern P8Motion g_left_sister_motion_seq;
extern s32 g_left_sister_motion_seq_done;
extern P8Motion g_center_sister_motion_seq;
extern s32 g_center_sister_motion_seq_done;
extern P8Motion g_right_sister_motion_seq;
extern s32 g_right_sister_motion_seq_done;
extern MagusSummonWork *g_scene_work;

extern void effect_chr_load_start(s32);
extern s32 effect_chr_load_poll(s32);
extern s32 effect_target_get_chr_id(s32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, s32);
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
extern s32 particle_mgr_start(void *, void *, s32, float, s32, s32, s32);
extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_zoom_blur_start(ScreenProjection *, s32);

void magus_summon_script_task(P8Task *task);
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
    u8 *base;
    EffectTargetTable *targets;
    s32 id;
    P8PppMgr *mgr;
    P8Task *task;

    op_oef2_set2(g_sound_oef2_data);
    base = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_scene_work = (MagusSummonWork *)(base + 0x1A0000);

    targets = &g_targets;
    id = effect_target_get_chr_id(-1);
    targets->ids[1] = ++id;
    targets->handles[id] = (uptr)MsGetChrHandle(id);
    targets->ids[2] = ++id;
    targets->handles[id] = (uptr)MsGetChrHandle(id);
    targets->count = 3;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    magus_summon_work_init();
    magus_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(magus_summon_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(base + 0x180000, 0x400);

    task = effect_task_alloc(magus_summon_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void magus_summon_script_task(P8Task *task)
{
    MagusSummonWork *work = g_scene_work;
    s32 finished;

    finished = run_scene_scripts();
    if (finished == 0) {
        copy_vec(work->chrMatrices[0].r[3].f, work->poses[0].position.f);
        copy_vec(work->chrMatrices[1].r[3].f, work->poses[1].position.f);
        copy_vec(work->chrMatrices[2].r[3].f, work->poses[2].position.f);
        copy_vec(work->chrMatrices[3].r[3].f, work->poses[3].position.f);
        copy_vec(work->chrMatrices[4].r[3].f, work->poses[4].position.f);
        copy_vec(work->chrMatrices[5].r[3].f, work->poses[5].position.f);
        copy_vec(work->chrMatrices[6].r[3].f, work->poses[6].position.f);
        effect_motion_seq_update(&g_summoner_motion_seq);
        effect_motion_seq_update(&g_left_sister_motion_seq);
        effect_motion_seq_update(&g_center_sister_motion_seq);
        effect_motion_seq_update(&g_right_sister_motion_seq);
        effect_camera_update_all();
    } else {
        work->finished = 1;
        magus_summon_cleanup();
        effect_task_free(task);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    MagusSummonWork *work = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void magus_summon_work_init(void)
{
    float casterPos[4];
    float casterAngles[4];
    MagusSummonWork *work;
    float *angles;

    work = g_scene_work;
    effect_target_get_pos(0, casterPos, 0);
    copy_vec(work->origin.f, casterPos);
    casterAngles[0] = 0.0f;
    casterAngles[1] = effect_target_get_yaw(0);
    {
        float *dst = work->poses[0].rotation.f;
        casterAngles[2] = 0.0f;
        casterAngles[3] = 0.0f;
        angles = casterAngles;
        copy_vec(dst, angles);
    }
    copy_vec(work->poses[0].position.f, casterPos);
    effect_target_set_org_mtx(0, &work->chrMatrices[0]);
    effect_target_make_scale_rot_mtx(0, &work->chrMatrices[0], angles);
    copy_vec(work->chrMatrices[0].r[3].f, work->poses[0].position.f);

    copy_vec(work->poses[1].rotation.f, angles);
    copy_vec(work->poses[1].position.f, casterPos);
    effect_target_set_org_mtx(-1, &work->chrMatrices[1]);
    effect_target_make_scale_rot_mtx(-1, &work->chrMatrices[1], angles);
    copy_vec(work->chrMatrices[1].r[3].f, work->poses[1].position.f);

    copy_vec(work->poses[2].rotation.f, angles);
    copy_vec(work->poses[2].position.f, casterPos);
    effect_target_set_org_mtx(1, &work->chrMatrices[2]);
    effect_target_make_scale_rot_mtx(1, &work->chrMatrices[2], angles);
    copy_vec(work->chrMatrices[2].r[3].f, work->poses[2].position.f);

    copy_vec(work->poses[3].rotation.f, angles);
    copy_vec(work->poses[3].position.f, casterPos);
    effect_target_set_org_mtx(2, &work->chrMatrices[3]);
    effect_target_make_scale_rot_mtx(2, &work->chrMatrices[3], angles);
    copy_vec(work->chrMatrices[3].r[3].f, work->poses[3].position.f);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    work->finished = 0;
    work->yaw = casterAngles[1];
    g_summoner_motion_seq_done = 1;
    g_left_sister_motion_seq_done = 1;
    g_center_sister_motion_seq_done = 1;
    g_right_sister_motion_seq_done = 1;
}

void magus_summon_camera_init(void)
{
    MagusSummonWork *work = g_scene_work;
    EffectCamera *camera;

    effect_camera_init(0);
    camera = effect_camera_get_slot(0);
    camera->useTransform = 1;
    sceVu0UnitMatrix(camera);
    sceVu0RotMatrixY(camera, camera, work->yaw);
    copy_vec(camera->transform.m[3], work->poses[0].position.f);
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
    float rot[4];
    float offset[4];
    MagusSummonWork *work = g_scene_work;
    EffectTargetTable *targets = &g_targets;
    void *chr;

    chr = effect_chr_alloc_with_mgrp(0x301A);
    targets->handles[0x20] = (uptr)chr;
    targets->ids[3] = 0x20;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(0x301B);
    targets->handles[0x21] = (uptr)chr;
    targets->ids[4] = 0x21;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(0x301C);
    targets->handles[0x22] = (uptr)chr;
    targets->ids[5] = 0x22;
    Ch_EnClip(chr, 0);

    targets->count += 3;

    rot[0] = 0.0f;
    rot[1] = work->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(work->poses[1].position.f, work->origin.f);
    offset[0] = -16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[1].position.f, offset);

    copy_vec(work->poses[2].position.f, work->origin.f);
    offset[0] = 0.0f;
    offset[2] = 15.5f;
    vec3_add_rotated_offset(rot, work->poses[2].position.f, offset);

    copy_vec(work->poses[3].position.f, work->origin.f);
    offset[0] = 16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[3].position.f, offset);

    effect_target_set_org_mtx(3, &work->chrMatrices[4]);
    copy_vec(work->poses[4].rotation.f, work->poses[1].rotation.f);
    {
        float *dst = work->poses[4].position.f;
        copy_vec(dst, work->poses[1].position.f);
    }
    work->poses[4].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(3, &work->chrMatrices[4], work->poses[4].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[4], 2.2f);
    effect_target_set_org_mtx_scale(3, 2.2f);

    effect_target_set_org_mtx(4, &work->chrMatrices[5]);
    copy_vec(work->poses[5].rotation.f, work->poses[2].rotation.f);
    {
        float *dst = work->poses[5].position.f;
        copy_vec(dst, work->poses[2].position.f);
    }
    work->poses[5].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(4, &work->chrMatrices[5], work->poses[5].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[5], 2.0f);
    effect_target_set_org_mtx_scale(4, 2.0f);

    effect_target_set_org_mtx(5, &work->chrMatrices[6]);
    copy_vec(work->poses[6].rotation.f, work->poses[3].rotation.f);
    {
        float *dst = work->poses[6].position.f;
        copy_vec(dst, work->poses[3].position.f);
    }
    work->poses[6].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(5, &work->chrMatrices[6], work->poses[6].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[6], 2.0f);
    effect_target_set_org_mtx_scale(5, 2.0f);
}

void magus_summon_short_dim_focus(void)
{
    MagusSummonWork *work = g_scene_work;
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
}

#define MAGUS_SISTERS 1
#define MAGUS_GLIDE_FRAMES g_sister_glide_frames
#include "group11/09555_magus_sisters_summon/magus_sisters.inc.c"
