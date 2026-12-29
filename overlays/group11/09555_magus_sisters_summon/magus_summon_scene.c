/* Effect 09555: summoning scene of the three Magus Sisters. The effect belongs to one of them, the next two character
 * ids are the others; all start hidden. One script runs the characters and effects, a second one the camera and
 * sounds. Three models grow at three places, then a glow and a trail follow the weapon of the first target. Then the
 * sisters replace the models one by one, each with a flash and blur. Effect 09646 uses the same models. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/camera/effect_camera.h"

#include "shared/battle/resident_api.h"
#include "shared/math/vector_ops.h"
#include "magus_summon_scene_work.h"
#include "shared/script/scene_scripts.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern s32 g_effect_id;
extern s32 g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8Motion g_summoner_motion_seq;
extern s32 g_summoner_motion_seq_done;
extern P8Motion g_left_sister_motion_seq;
extern s32 g_left_sister_motion_seq_done;
extern P8Motion g_center_sister_motion_seq;
extern s32 g_center_sister_motion_seq_done;
extern P8Motion g_right_sister_motion_seq;
extern s32 g_right_sister_motion_seq_done;
extern u8 g_effect_oef2_data[];
extern u8 g_se_oef2_data[];
extern u8 g_work_mem[];

void *memcpy(void *, const void *, u32);

void magus_summon_cleanup(void);
s32 effect_target_get_chr_id(s32);
float effect_target_get_yaw(s32);
void effect_target_get_pos(s32, void *, s32);
void effect_target_set_visible(s32, s32);
void effect_target_set_visible_appear(s32, s32);
void effect_target_set_org_mtx(s32, void *);
void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern int effect_motion_seq_update(P8Motion *);
void effect_set_map_color_mod(s32);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_free(void *);
void effect_task_enqueue(P8Task *);
void particle_mgr_init(void *, void *, void *, s32);
s32 particle_mgr_update(void *, void *);
void effect_camera_init(s32);
void effect_camera_update_all(void);
EffectCamera *effect_camera_get_slot(s32);
void effect_script_start(EffectScript *, EffectScriptWord *);
void *animated_particle_pool_init(void *, s32);

void magus_summon_script_task(P8Task *task);
void magus_summon_particles_task(P8Task *);
void magus_summon_work_init(void);
void magus_summon_camera_init(void);

s32 magus_summon_scene_init(void)
{
    u8 *base;
    EffectTargetTable *targets;
    P8PppMgr *mgr;
    s32 idx;
    P8Task *t;

    op_oef2_set2(g_se_oef2_data);
    base = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_scene_work = (MagusSummonWork *)(base + 0x1A0000);

    targets = &g_targets;
    idx = effect_target_get_chr_id(-1);
    targets->ids[1] = ++idx;
    targets->handles[idx] = (uptr)MsGetChrHandle(idx);
    targets->ids[2] = ++idx;
    targets->handles[idx] = (uptr)MsGetChrHandle(idx);
    targets->count = 3;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    magus_summon_work_init();
    magus_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(magus_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(base + 0x180000, 0x400);
    t = effect_task_alloc(magus_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void magus_summon_script_task(P8Task *task)
{
    MagusSummonWork *w = g_scene_work;
    s32 ret;

    ret = run_scene_scripts();
    if (ret == 0) {
        copy_vec(&w->chrMatrices[0].r[3], &w->poses[0].position);
        copy_vec(&w->chrMatrices[1].r[3], &w->poses[1].position);
        copy_vec(&w->chrMatrices[2].r[3], &w->poses[2].position);
        copy_vec(&w->chrMatrices[3].r[3], &w->poses[3].position);
        copy_vec(&w->chrMatrices[4].r[3], &w->poses[4].position);
        copy_vec(&w->chrMatrices[5].r[3], &w->poses[5].position);
        copy_vec(&w->chrMatrices[6].r[3], &w->poses[6].position);
        effect_motion_seq_update(&g_summoner_motion_seq);
        effect_motion_seq_update(&g_left_sister_motion_seq);
        effect_motion_seq_update(&g_center_sister_motion_seq);
        effect_motion_seq_update(&g_right_sister_motion_seq);
        effect_camera_update_all();
    } else {
        w->finished = 1;
        magus_summon_cleanup();
        effect_task_free(task);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    MagusSummonWork *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void magus_summon_work_init(void)
{
    MagusSummonWork *w = g_scene_work;
    float pos[4];
    float rotation[4];

    effect_target_get_pos(0, pos, 0);
    copy_vec(&w->origin, pos);
    rotation[0] = 0.0f;
    rotation[1] = effect_target_get_yaw(0);
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    copy_vec(&w->poses[0].rotation, rotation);
    copy_vec(&w->poses[0].position, pos);
    effect_target_set_org_mtx(0, &w->chrMatrices[0]);
    effect_target_make_scale_rot_mtx(0, &w->chrMatrices[0], rotation);
    copy_vec(&w->chrMatrices[0].r[3], &w->poses[0].position);

    copy_vec(&w->poses[1].rotation, rotation);
    copy_vec(&w->poses[1].position, pos);
    effect_target_set_org_mtx(-1, &w->chrMatrices[1]);
    effect_target_make_scale_rot_mtx(-1, &w->chrMatrices[1], rotation);
    copy_vec(&w->chrMatrices[1].r[3], &w->poses[1].position);

    copy_vec(&w->poses[2].rotation, rotation);
    copy_vec(&w->poses[2].position, pos);
    effect_target_set_org_mtx(1, &w->chrMatrices[2]);
    effect_target_make_scale_rot_mtx(1, &w->chrMatrices[2], rotation);
    copy_vec(&w->chrMatrices[2].r[3], &w->poses[2].position);

    copy_vec(&w->poses[3].rotation, rotation);
    copy_vec(&w->poses[3].position, pos);
    effect_target_set_org_mtx(2, &w->chrMatrices[3]);
    effect_target_make_scale_rot_mtx(2, &w->chrMatrices[3], rotation);
    copy_vec(&w->chrMatrices[3].r[3], &w->poses[3].position);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->finished = 0;
    w->yaw = rotation[1];
    g_summoner_motion_seq_done = 1;
    g_left_sister_motion_seq_done = 1;
    g_center_sister_motion_seq_done = 1;
    g_right_sister_motion_seq_done = 1;
}

void magus_summon_camera_init(void)
{
    MagusSummonWork *w = g_scene_work;
    EffectCamera *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, w->yaw);
    copy_vec(&obj->transform.q[3], &w->poses[0].position);
}
