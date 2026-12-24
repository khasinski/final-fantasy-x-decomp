#include "vector_ops.h"
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "model_trail.h"
#include "common.h"

static __inline__ void copy_vec4(void *dst, void *src)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc keeps base pointer in s1 and secondary pointer in s0 (merging swaps s0/s1). */
    MMI_COPY_LQ_A3_SRC(src);
    MMI_COPY_SQ_A3(dst);
}

extern u8 g_stream_oef2_data[];
extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern u32 g_effect_id;
extern u32 g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern u32 g_caster_motion_seq_done;
extern CompactFadeScene *g_scene_work;
extern void *g_bahamut_mdc;
extern void *g_shape_packet_buf;
extern void *g_shape_packet_ptr;

void op_oef2_set2(void *a0);
void particle_mgr_init(P8PppMgr *a0, void *a1, void *a2, int a3);
void dark_bahamut_summon_work_init(void);
void bahamut_summon_build_mdc_model(void);
void bahamut_summon_camera_init(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int a0);
void op_et_tex_load_triger(int a0);
int MsPauseChrEffectAll(int a0);
u8 *effect_task_alloc(void *fn);
void effect_task_enqueue(void *a0);
void dark_bahamut_summon_script_task(void *a0);
void bahamut_summon_particles_task(void);
void shape_draw_work_reset(void);
int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
void bahamut_summon_back_color_lerp_step(void *a0);
void effect_camera_update_all(void);
void dark_bahamut_summon_scene_cleanup(void);
void effect_task_free(void *a0);
int particle_mgr_update(P8PppMgr *a0, void *a1);
extern void MsEffectTerminate(int);
void effect_target_get_pos(int a0, void *a1, int a2);
float effect_target_get_yaw(int a0);
void effect_target_set_org_mtx(int a0, void *a1);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
void effect_target_set_visible_appear(int a0, int a1);
void effect_target_set_visible(int a0, int a1);
void bahamut_summon_back_color_lerp_start(void *a0, int a1);
void effect_camera_init(int a0);
EffectCamera *effect_camera_get_slot(int a0);
void sceVu0UnitMatrix(void *a0);
void sceVu0RotMatrixY(void *a0, void *a1, float a2);
void effect_target_set_draw_en_effect(int a0, int a1);
void effect_target_set_shadow(int a0, int a1);
void effect_target_set_transparent(int a0, int a1, float a2);
void effect_camera_free(void);
void effect_target_bindeff_on(int a0);
void effect_set_map_render(int a0);

int dark_bahamut_summon_scene_init(void)
{
    u8 *s0;
    P8PppMgr *s1;
    u8 *p;

    op_oef2_set2(g_stream_oef2_data);
    s0 = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s0 + 0x40000;
    g_shape_packet_buf = s0 + 0x140000;
    g_bahamut_mdc = s0 + 0x180000;
    g_scene_work = (CompactFadeScene *)(s0 + 0x1C0000);
    s1 = &g_particle_mgr;
    s1->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s1, g_particle_prop_ops, s0, 0x40000);
    dark_bahamut_summon_work_init();
    bahamut_summon_build_mdc_model();
    bahamut_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    op_et_tex_load_triger(0);
    MsPauseChrEffectAll(0);
    p = effect_task_alloc(dark_bahamut_summon_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);
    p = effect_task_alloc(bahamut_summon_particles_task);
    p[0x18] = 2;
    effect_task_enqueue(p);
    return 0;
}

void dark_bahamut_summon_script_task(void *a0)
{
    CompactFadeScene *scene = g_scene_work;
    int s0;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0 = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (s0 == 0) {
        copy_vec(scene->model[3], scene->position);
        effect_motion_seq_update(&g_caster_motion_seq);
        bahamut_summon_back_color_lerp_step(&scene->backColor);
        effect_camera_update_all();
    } else {
        scene->set.finished = 1;
        dark_bahamut_summon_scene_cleanup();
        effect_task_free(a0);
    }
}

void bahamut_summon_particles_task(void)
{
    CompactFadeScene *scene = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (scene->set.finished == 1) {
            MsEffectTerminate(g_effect_id);
        }
    }
}

void dark_bahamut_summon_work_init(void)
{
    float v0[4];
    float v1[4];
    CompactFadeScene *scene = g_scene_work;
    float (*model)[4];
    ModelColorFade *fade;

    effect_target_get_pos(-1, v0, 0);
    copy_vec4(scene->origin, v0);
    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    {
        float *dst = scene->angles;
        MMI_COPY_VEC_A3(dst, v1);
    }
    copy_vec4(scene->position, v0);
    model = scene->model;
    effect_target_set_org_mtx(-1, model);
    effect_target_make_scale_rot_mtx(-1, model, v1);
    copy_vec4(scene->model[3], scene->position);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    scene->set.yaw = v1[1];
    fade = &scene->backColor;
    fade->current[0] = 0;
    fade->current[1] = 0;
    fade->current[2] = 0;
    fade->current[3] = 0x80;
    bahamut_summon_back_color_lerp_start(fade->current, 1);
    scene->set.updateTask = 0;
    scene->set.drawTask = 0;
    scene->set.finished = 0;
    g_caster_motion_seq_done = 1;
}

void bahamut_summon_camera_init(void)
{
    CompactFadeScene *scene = g_scene_work;
    EffectCamera *s0;

    effect_camera_init(0);
    s0 = effect_camera_get_slot(0);
    s0->useTransform = 1;
    sceVu0UnitMatrix(s0);
    sceVu0RotMatrixY(s0, s0, scene->set.yaw);
    copy_vec(s0->transform.m[3], scene->position);
}

void dark_bahamut_summon_scene_cleanup(void)
{
    effect_target_set_draw_en_effect(-1, 0);
    effect_target_set_shadow(-1, -1);
    effect_target_set_transparent(-1, 1, 1.0f);
    effect_camera_free();
    op_et_tex_load_triger(1);
    MsPauseChrEffectAll(1);
    effect_target_bindeff_on(-1);
    effect_set_map_render(1);
}

void bahamut_summon_back_color_lerp_start(void *a0, int a1)
{
    CompactFadeScene *scene = g_scene_work;
    ModelColorFade *fade = &scene->backColor;

    {
        s32 *dst = scene->backColor.start;
        MMI_COPY_VEC_A3(dst, fade);
    }
    {
        s32 *dst = scene->backColor.end;
        MMI_COPY_VEC_A3(dst, a0);
    }
    fade->remaining = a1;
    fade->duration = a1;
}
