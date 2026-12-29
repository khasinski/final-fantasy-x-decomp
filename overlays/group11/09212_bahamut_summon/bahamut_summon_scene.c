/* Effect 09212: starts and runs the scene in which the caster arrives, turning and with four trails behind it. It
 * sets up particles, camera and a copy of the caster's model, starts two effect scripts, runs them every frame and
 * restores the character and map drawing at the end. In 09212 the caster is hidden first, rises, then comes down from
 * above and lands with a blur and a camera shake. Also used by 09643. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/camera/effect_camera.h"
#include "bahamut_summon_scene.h"

#include "shared/battle/resident_api.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"
#include "shared/script/scene_scripts.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern s32 g_effect_id;
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8Motion g_summoner_motion_seq;
extern s32 g_summoner_motion_seq_done;
extern P8Motion g_caster_motion_seq;
extern s32 g_caster_motion_seq_done;
extern BahamutSummonWork *g_scene_work;
extern void *g_bahamut_mdc;
extern u8 g_effect_oef2_data[];
extern u8 g_stream_oef2_data[];
extern u8 g_work_mem[];

void *memcpy(void *, const void *, u32);
void op_et_notice3_origin_on(void);

void bahamut_summon_back_color_lerp_step(void *);
void bahamut_summon_build_mdc_model(void);
void effect_target_set_shadow(s32, s32);
void effect_set_map_render(s32);

void bahamut_summon_script_task(P8Task *task);
void bahamut_summon_particles_task(P8Task *);
void bahamut_summon_work_init(void);
void bahamut_summon_camera_init(void);
void bahamut_summon_scene_cleanup(void);

s32 bahamut_summon_scene_init(void)
{
    u8 *base;
    P8PppMgr *mgr;
    P8Task *t;

    op_oef2_set2(g_stream_oef2_data);
    base = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_bahamut_mdc = base + 0x180000;
    g_scene_work = (BahamutSummonWork *)(base + 0x1C0000);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    bahamut_summon_work_init();
    bahamut_summon_build_mdc_model();
    bahamut_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(bahamut_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(bahamut_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void bahamut_summon_script_task(P8Task *task)
{
    BahamutSummonWork *w = g_scene_work;
    s32 ret;

    ret = run_scene_scripts();
    if (ret == 0) {
        copy_vec(&w->summonerMtx.r[3].q, &w->summonerPos.q);
        copy_vec(&w->casterMtx.r[3].q, &w->casterPos.q);
        effect_motion_seq_update(&g_summoner_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        bahamut_summon_back_color_lerp_step(&w->backColorCur);
        effect_camera_update_all();
    } else {
        w->finished = 1;
        bahamut_summon_scene_cleanup();
        effect_task_free(task);
    }
}

void bahamut_summon_particles_task(P8Task *task)
{
    BahamutSummonWork *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void bahamut_summon_work_init(void)
{
    BahamutSummonWork *w = g_scene_work;
    float pos[4];
    float rot[4];

    effect_target_get_pos(0, pos, 0);
    copy_vec(&w->originPos.q, pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(0);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    copy_vec(&w->summonerRot.q, rot);
    copy_vec(&w->summonerPos.q, pos);
    effect_target_set_org_mtx(0, &w->summonerMtx);
    effect_target_make_scale_rot_mtx(0, &w->summonerMtx, rot);
    copy_vec(&w->summonerMtx.r[3].q, &w->summonerPos.q);
    copy_vec(&w->casterRot.q, rot);
    copy_vec(&w->casterPos.q, pos);
    effect_target_set_org_mtx(-1, &w->casterMtx);
    effect_target_make_scale_rot_mtx(-1, &w->casterMtx, rot);
    copy_vec(&w->casterMtx.r[3].q, &w->casterPos.q);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    w->baseYaw = rot[1];
    {
        s32 *ec0 = &w->backColorCur.s.r;
        w->backColorCur.s.r = 0;
        ec0[1] = 0;
        ec0[2] = 0;
        ec0[3] = 0x80;
        bahamut_summon_back_color_lerp_start(ec0, 1);
    }
    w->finished = 0;
    w->w31C0 = 0;
    w->auxTask = 0;
    g_summoner_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
}

void bahamut_summon_camera_init(void)
{
    BahamutSummonWork *w = g_scene_work;
    EffectCamera *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, w->baseYaw);
    copy_vec(&obj->transform.q[3], &w->summonerPos.q);
}

void bahamut_summon_scene_cleanup(void)
{
    effect_target_set_draw_en_effect(-1, 0);
    effect_target_set_shadow(-1, -1);
    effect_target_set_transparent(-1, 1.0f, 1);
    effect_camera_free();
    op_et_tex_load_triger(1);
    MsPauseChrEffectAll(1);
    op_et_notice3_origin_on();
    effect_target_bindeff_on(-1);
    effect_set_map_render(1);
}

void bahamut_summon_back_color_lerp_start(void *color, s32 frames)
{
    BahamutSummonWork *w = g_scene_work;
    s32 *f = &w->backColorCur.s.r;

    copy_vec(&w->backColorStart, f);
    copy_vec(&w->backColorEnd, color);
    f[0x34 / 4] = frames;
    f[0x30 / 4] = frames;
}
