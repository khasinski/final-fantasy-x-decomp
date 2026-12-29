/* Effect 09631 (Summon): starts the scene and runs its two scripts, one for the caster and the effects, one for
 * camera and sound. The map is switched off in front of a dark blue background. The caster flies in turning, with
 * trails on four bones, shoots up, falls back from high above and lands on the map, which is visible again; the
 * landing brings particles, blur and a camera shake. */
#include "shared/math/vector_ops.h"
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/camera/effect_camera.h"
#include "common.h"
#include "scene_work.h"
#include "shared/script/scene_scripts.h"

extern u8 g_stream_oef2_data[];
extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr;
extern P8Motion g_caster_motion_seq;
extern u32 g_effect_id;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern u32 g_caster_motion_seq_done;
extern void *g_bahamut_mdc;

void op_oef2_set2(void *res);
void particle_mgr_init(P8PppMgr *mgr, void *data, void *buf, int size);
void dark_bahamut_summon_work_init(void);
void bahamut_summon_build_mdc_model(void);
void bahamut_summon_camera_init(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int on);
void op_et_tex_load_triger(int on);
int MsPauseChrEffectAll(int on);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void dark_bahamut_summon_script_task(P8Task *);
void bahamut_summon_particles_task(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
void bahamut_summon_back_color_lerp_step(void *fade);
void effect_camera_update_all(void);
void dark_bahamut_summon_scene_cleanup(void);
void effect_task_free(P8Task *);
int particle_mgr_update(P8PppMgr *mgr, void *packet);
extern void MsEffectTerminate(int);
void effect_target_get_pos(int idx, void *pos, int mode);
float effect_target_get_yaw(int idx);
void effect_target_set_org_mtx(int idx, void *dst);
void effect_target_make_scale_rot_mtx(int idx, void *dst, void *angles);
void effect_target_set_visible_appear(int idx, int visible);
void effect_target_set_visible(int idx, int visible);
void bahamut_summon_back_color_lerp_start(void *color, int frames);
void effect_camera_init(int count);
EffectCamera *effect_camera_get_slot(int id);
void sceVu0UnitMatrix(void *dst);
void sceVu0RotMatrixY(void *dst, void *src, float angle);
void effect_target_set_draw_en_effect(int idx, int on);
void effect_target_set_shadow(int idx, int on);
void effect_target_set_transparent(int idx, int frames, float alpha);
void effect_camera_free(void);
void effect_target_bindeff_on(int idx);
void effect_set_map_render(int on);

int dark_bahamut_summon_scene_init(void)
{
    u8 *base;
    P8PppMgr *mgr;
    P8Task *task;

    op_oef2_set2(g_stream_oef2_data);
    base = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_bahamut_mdc = base + 0x180000;
    g_scene_work = (DarkBahamutWork *)(base + 0x1C0000);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    dark_bahamut_summon_work_init();
    bahamut_summon_build_mdc_model();
    bahamut_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    op_et_tex_load_triger(0);
    MsPauseChrEffectAll(0);
    task = effect_task_alloc(dark_bahamut_summon_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    task = effect_task_alloc(bahamut_summon_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void dark_bahamut_summon_script_task(P8Task *task)
{
    DarkBahamutWork *work = g_scene_work;
    int finished;

    finished = run_scene_scripts();
    if (finished == 0) {
        copy_vec(work->model[3], work->position);
        effect_motion_seq_update(&g_caster_motion_seq);
        bahamut_summon_back_color_lerp_step(&work->backColor);
        effect_camera_update_all();
    } else {
        work->set.finished = 1;
        dark_bahamut_summon_scene_cleanup();
        effect_task_free(task);
    }
}

void bahamut_summon_particles_task(P8Task *task)
{
    DarkBahamutWork *work = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (work->set.finished == 1) {
            MsEffectTerminate(g_effect_id);
        }
    }
}

void dark_bahamut_summon_work_init(void)
{
    float casterPos[4];
    float casterAngles[4];
    DarkBahamutWork *work = g_scene_work;
    ModelColorFade *fade;

    effect_target_get_pos(-1, casterPos, 0);
    copy_vec(work->origin, casterPos);
    casterAngles[0] = 0.0f;
    casterAngles[1] = effect_target_get_yaw(-1);
    casterAngles[2] = 0.0f;
    casterAngles[3] = 0.0f;
    copy_vec(work->angles, casterAngles);
    copy_vec(work->position, casterPos);
    effect_target_set_org_mtx(-1, work->model);
    effect_target_make_scale_rot_mtx(-1, work->model, casterAngles);
    copy_vec(work->model[3], work->position);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    work->set.yaw = casterAngles[1];
    fade = &work->backColor;
    fade->current[0] = 0;
    fade->current[1] = 0;
    fade->current[2] = 0;
    fade->current[3] = 0x80;
    bahamut_summon_back_color_lerp_start(fade->current, 1);
    work->set.updateTask = 0;
    work->set.drawTask = 0;
    work->set.finished = 0;
    g_caster_motion_seq_done = 1;
}

void bahamut_summon_camera_init(void)
{
    DarkBahamutWork *work = g_scene_work;
    EffectCamera *camera;

    effect_camera_init(0);
    camera = effect_camera_get_slot(0);
    camera->useTransform = 1;
    sceVu0UnitMatrix(camera);
    sceVu0RotMatrixY(camera, camera, work->set.yaw);
    copy_vec(camera->transform.m[3], work->position);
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

void bahamut_summon_back_color_lerp_start(void *color, int frames)
{
    ModelColorFade *fade = &g_scene_work->backColor;

    MMI_COPY_VEC_A3(fade->start, fade->current);
    MMI_COPY_VEC_A3(fade->end, color);
    fade->remaining = frames;
    fade->duration = frames;
}
