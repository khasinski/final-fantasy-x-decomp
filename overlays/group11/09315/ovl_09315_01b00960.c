/* Effect 09315 (Karma): eight trails fly from the caster to the first target while the screen turns darker. From
 * frame 50 they start one after the other at bone 24 of the caster, follow random Bezier curves for 30 frames and
 * leave a particle where they arrive; each trail is drawn as animated sprites with a haze that distorts the screen
 * behind them. The hit particle starts 35 frames after the last trail and applies the damage to all targets. */
#include "p8_motion.h"
#include "haze_scene.h"
#include "p8_particle_setup.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern u8 *g_shape_packet_buf;
extern P8PObj g_caster_bone_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;

extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void karma_spawn_trails_task(P8Task *);
extern void effect_anchor_sync_pobj_pos(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void effect_set_map_color_mod(int);
extern void effect_se_play(void *, int, int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

int karma_scene_init(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *p;
    HazeScene *scene;
    P8Fade *fade;
    P8Task *proc;
    P8PppMgr *manager;

    p = g_work_mem;
    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = (HazeScene *)(p + 0x180000);

    manager = &g_particle_mgr;
    manager->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(manager, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(manager, &g_caster_bone_particle, 0, 0x1E, 0, 0, 0.055f);
    effect_target_get_pos(-1, g_caster_bone_particle.trans.f, 0);
    g_caster_bone_particle.rot.v.y = effect_target_get_yaw(-1);
    g_caster_bone_particle.on_tick = effect_anchor_sync_pobj_pos;

    scene = g_scene_work;
    effect_target_get_pos(-1, v0, 0);
    fade = scene->fades;
    effect_target_get_pos(0, v1, 0);
    vec3_dir_to_pitch_yaw(v2, v1, v0);

    scene->yaw = v2[1];
    scene->spawnDelay = 0x32;
    scene->pending = 8;
    scene->finished = 0;

    effect_screen_fade_gray_start(fade, 0x3C, 0, 1.0f, 0.5f);
    fade->end[0] = 0.7f;
    fade->end[2] = 0.7f;
    effect_set_map_color_mod(1);
    effect_se_play(&g_effect_oef2_data, 0, 0x40, 0x100);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    proc = effect_task_alloc(shape_draw_work_reset_packet);
    proc->group = 1;
    effect_task_enqueue(proc);

    proc = effect_task_alloc(karma_spawn_trails_task);
    effect_task_enqueue(proc);

    proc = effect_task_alloc(effect_script_particles_poll);
    proc->group = 2;
    effect_task_enqueue(proc);

    return 0;
}
