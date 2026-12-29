/* Effect 09606 (Death): the dying caster dissolves, in the same scene as 09293. This init starts the caster's
 * motions, six particles, the sounds, a flash and the darkening of the picture, which goes back after 350 frames. A
 * copy of the caster's model is then drawn that is transparent inside six growing spheres, until nothing is left. The
 * tasks that move and draw all this every frame are in shared/draw/dissolve/dissolve_scene.c. */
#include "shared/motion/motion_sequence.h"
#include "shared/color/color_track.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

typedef union Ovl09606Vec {
    float f[4];
    u_long128 q;
} Ovl09606Vec;

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void death_effect_update_task(P8Task *);
extern void death_blade_spark_emitter_task(P8Task *);
extern u8 death_sync_par_to_bone45_cb[];
extern u8 death_aura_activate_cb[];
extern P8Motion g_caster_motion_seq;
extern P8PObj g_death_particles[];
extern ColorTrack g_screen_flash;
extern P8Fade g_screen_fades[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 *g_caster_mdc;
extern u8 *g_shape_packet_buf;
extern int g_dissolve_started;
extern int g_dissolve_final_growth;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

void death_aura_nodes_init(void);
void death_target_apply_tex_and_mdc(void);
float effect_target_get_yaw(int idx);
void effect_target_get_pos(int idx, float *out, int kind);
void effect_target_set_draw_en_effect(int idx, int on);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_set_map_color_mod(int on);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *task);
void particle_mgr_init(void *mgr, void *data, void *buf, int size);
void *particle_mgr_start(void *mgr, void *obj, int idx, float scale, int delay, int trigger, void *on_frame);
void *simple_particle_pool_init(void *particles, int count);
void effect_color_flash_start(void *track, int frames);
void effect_screen_fade_gray_start(P8Fade *fade, float start, float end, int duration, int delay);
void effect_sound_follower_start(P8SoundFollower *obj, void *res, void *cmds, int mode);

int dissolve_death_alt_scene_init(void)
{
    u8 *base = g_work_mem;
    float casterPos[4];
    float yaw;
    P8PppMgr *manager;
    P8PObj *particle;
    P8Task *task;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_caster_mdc = base + 0x150000;

    manager = &g_particle_mgr;
    manager->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(manager, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(-1, casterPos, 0);
    yaw = effect_target_get_yaw(-1);

    particle = &g_death_particles[0];
    particle_mgr_start(&g_particle_mgr, particle, 3, 0.06f, 10, -1, 0);
    MMI_COPY_VEC_A3(particle->trans.f, casterPos);
    particle->rot.v.y = yaw;
    particle->trans.f[1] -= 30.0;

    particle = &g_death_particles[1];
    particle_mgr_start(&g_particle_mgr, particle, 3, 0.06f, 35, -1, 0);
    MMI_COPY_VEC_A3(particle->trans.f, casterPos);
    particle->rot.v.y = yaw;
    particle->trans.f[1] -= 30.0;

    particle = &g_death_particles[2];
    particle_mgr_start(&g_particle_mgr, particle, 1, 0.6f, 98, 0, death_sync_par_to_bone45_cb);
    particle->offset.v.x += 500.0f;

    particle = &g_death_particles[3];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0.03f, 118, -1, 0);
    MMI_COPY_VEC_A3(particle->trans.f, casterPos);
    particle->rot.v.y = yaw;
    particle->trans.f[1] -= 10.0f;
    particle->offset.v.z -= 20.0f;

    particle = &g_death_particles[4];
    particle_mgr_start(&g_particle_mgr, particle, 5, 0.52f, 168, -1, 0);
    MMI_COPY_VEC_A3(particle->trans.f, casterPos);
    particle->rot.v.y = yaw;
    particle->trans.f[1] -= 20.0f;
    particle->offset.v.z -= 5.0f;

    particle = &g_death_particles[5];
    particle_mgr_start(&g_particle_mgr, particle, 2, 0.32f, 208, 0, death_aura_activate_cb);
    MMI_COPY_VEC_A3(particle->trans.f, casterPos);
    particle->rot.v.y = yaw;
    particle->trans.f[1] -= 12.0f;
    particle->offset.v.z -= 7.0f;

    death_target_apply_tex_and_mdc();
    effect_target_set_draw_en_effect(-1, 1);
    death_aura_nodes_init();

    g_dissolve_started = 0;
    g_dissolve_final_growth = 0;

    effect_sound_follower_start(&g_caster_sound_follower, g_effect_oef2_data, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;

    g_screen_flash.start[2] = 0x40;
    g_screen_flash.start[1] = 0x40;
    g_screen_flash.start[0] = 0x40;
    g_screen_flash.start[3] = 0x80;
    g_screen_flash.end[0] = 0x40;
    g_screen_flash.end[1] = 0x40;
    g_screen_flash.end[2] = 0x40;
    g_screen_flash.end[3] = 0;
    g_screen_flash.delay = 0;
    g_screen_flash.blend = 0x48;
    g_screen_flash.fix = 0;
    effect_color_flash_start(&g_screen_flash, 0x18);

    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.45f, 0x5A, 0);
    g_screen_fades[0].end[1] = 0.5f;
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.45f, 1.0f, 0x5A, 0x15E);
    g_screen_fades[1].start[1] = 0.5f;

    effect_set_map_color_mod(1);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);

    task = effect_task_alloc(death_blade_spark_emitter_task);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0x19;
    effect_task_enqueue(task);

    task = effect_task_alloc(death_blade_spark_emitter_task);
    task->arg.half[0] = 0x3C;
    task->arg.half[1] = 0x1A;
    effect_task_enqueue(task);

    task = effect_task_alloc(death_blade_spark_emitter_task);
    task->arg.half[0] = 0x69;
    task->arg.half[1] = 0x0C;
    effect_task_enqueue(task);

    simple_particle_pool_init(base + 0x190000, 0x100);

    task = effect_task_alloc(death_effect_update_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
