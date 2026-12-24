/* Effect 09297 (Death): The dying caster moves to a fixed point of the map, sinks 300 units straight down there and
 * is hidden at the end. An effect script (EffectScript) starts five particle effects around it and at two fixed
 * points, the sinking, the sounds, the camera views and a screen shake at their times. */
#include "effect_camera.h"
#include "particle_shake.h"
#include "task_transition.h"
#include "p8_character_path.h"
#include "effect_script.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "ovl_resident.h"

extern u8 g_heap_buf[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8CharacterPath g_caster_path;
extern ParticleShake g_screen_shake;
extern EffectScript g_scene_script;
extern P8PObj g_particles[6];
extern u8 g_res_data[];
extern u8 g_particle_prop_ops[];
extern const P8MotCmd g_caster_motion_cmds[];
extern EffectScriptWord g_scene_script_code[];
extern float g_camera_position_keys[];
extern float g_camera_target_keys[];

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_chr_path_start(P8CharacterPath *, int, void *, int, float, float, float);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_target_bindeff_off(int);
extern void effect_camera_init(int);
extern void effect_camera_set_active(int);
extern EffectCamera *effect_camera_get_slot(int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_script_run(EffectScript *);
extern int particle_mgr_update(P8PppMgr *, void *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_target_set_visible_appear(int, int);
extern void effect_camera_free(void);
extern void effect_task_terminate_after_delay(P8Task *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_gravity(int, int);
extern int effect_target_get_handle(int);
extern void Ch_EnMapID(int, int);
extern void effect_camera_track_set_table(EffectCamera *, int, float *, int, int);
extern void effect_screen_shake_start(ParticleShake *, int);

void sink_death_main_task(P8Task *task);

int sink_death_scene_init(void)
{
    float pos[4];
    u8 *heap = g_heap_buf;
    P8PppMgr *mgr = &g_particle_mgr;
    EffectCamera *cam;

    g_ppp_packet_buf = heap + 0x40000;
    g_particle_heap_buf = heap;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    pos[0] = -194.0f;
    pos[1] = 0.0f;
    pos[2] = 60.0f;
    pos[3] = 1.0f;
    effect_chr_path_start(&g_caster_path, -1, pos, 28, 0.7f, 1.3f, 0.99f);
    effect_motion_seq_init(-1, &g_caster_path.motion, g_caster_motion_cmds);
    effect_target_bindeff_off(-1);
    effect_camera_init(1);
    effect_camera_set_active(0);

    cam = effect_camera_get_slot(-1);
    cam->position.x = -376.0f;
    cam->position.y = 65.0f;
    cam->position.z = 199.0f;
    cam->target.x = -199.0f;
    cam->target.y = -5.0f;
    cam->target.z = 64.0f;

    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_task_enqueue(effect_task_alloc(sink_death_main_task));
    return 0;
}

void sink_death_main_task(P8Task *task)
{
    int a = effect_script_run(&g_scene_script);
    int b = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);

    if (b == 1 && a == 1) {
        effect_motion_seq_end(&g_caster_path.motion, 1);
        effect_target_set_visible_appear(-1, 0);
        effect_camera_free();
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}

void sink_death_start_emitters(void)
{
    P8PObj *obj;

    obj = &g_particles[2];
    particle_mgr_start(&g_particle_mgr, obj, 2, 0, 0, 0, 0.48f);
    effect_target_get_pos(-1, obj->trans.f, 2);
    obj->rot.v.y = effect_target_get_yaw(-1);
    obj->trans.f[1] -= 8.0f;
    obj->offset.v.x = -20.0f;
    obj->offset.v.z = 20.0f;

    obj = &g_particles[0];
    particle_mgr_start(&g_particle_mgr, obj, 0, 0x30, 0, 0, 0.8f);
    effect_target_get_pos(-1, obj->trans.f, 1);
    obj->rot.v.y = effect_target_get_yaw(-1);
    obj->trans.f[1] += 5.0f;
    obj->offset.v.z = 20.0f;

    obj = &g_particles[4];
    particle_mgr_start(&g_particle_mgr, obj, 4, 0x30, 0, 0, 0.6f);
    effect_target_get_pos(-1, obj->trans.f, 1);
    obj->rot.v.y = effect_target_get_yaw(-1);

    obj = &g_particles[1];
    particle_mgr_start(&g_particle_mgr, obj, 1, 0x64, 0, 0, 0.6f);
    obj->trans.f[0] = -194.0f;
    obj->trans.f[1] = 50.0f;
    obj->trans.f[2] = 60.0f;

    obj = &g_particles[5];
    particle_mgr_start(&g_particle_mgr, obj, 5, 0x8A, 0, 0, 0.5f);
    obj->trans.f[0] = -224.0f;
    obj->trans.f[1] = 30.0f;
    obj->trans.f[2] = 60.0f;
}

void sink_death_sink_path_start(void)
{
    float pos[4];
    P8CharacterPath *s = &g_caster_path;

    MsGetChrPos(s->characterId, pos);
    pos[3] = 1.0f;
    MMI_COPY_VEC_A3(&s->origin, pos);

    pos[1] += 300.0f;
    MMI_COPY_VEC_A3(&s->destination, pos);

    s->control[4].x = 0.0f;
    s->control[4].y = 300.0f;
    s->control[4].z = 0.0f;
    s->control[4].w = 1.0f;
    MMI_COPY_VEC_A3(&s->control[1], &s->control[4]);
    MMI_COPY_VEC_A3(&s->control[2], &s->control[4]);
    MMI_COPY_VEC_A3(&s->control[3], &s->control[4]);

    s->remaining = 50;
    s->increment = 0.02f;
    s->progress = 0.0f;
    effect_target_set_gravity(-1, 0);
    Ch_EnMapID(effect_target_get_handle(-1), 0);
}

void sink_death_cam_snap(void)
{
    EffectCamera *cam = effect_camera_get_slot(-1);

    cam->position.x = 128.0f;
    cam->position.y = -16.0f;
    cam->position.z = 62.0f;
    cam->target.x = -270.0f;
    cam->target.y = -13.0f;
    cam->target.z = 62.0f;
}

void sink_death_cam_track_start(void)
{
    EffectCamera *cam = effect_camera_get_slot(-1);

    effect_camera_track_set_table(cam, 0, g_camera_position_keys, 2, 40);
    effect_camera_track_set_table(cam, 1, g_camera_target_keys, 2, 40);
}

void sink_death_shake_start(void)
{
    ParticleShake *s = &g_screen_shake;

    effect_screen_shake_start(s, 0x30);
    s->curve[0][0] = 0.0f;
    s->curve[0][1] = 2.0f;
    s->curve[0][2] = 0.0f;
    s->curve[1][0] = 0.0f;
    s->curve[1][1] = 0.0f;
    s->curve[1][2] = 0.0f;
}
