/* Effect 09293 (Death): The dying caster dissolves. The scene draws a copy of its model that is transparent inside
 * six spheres; these pulse at first and then grow. Before that, particles and sparks appear around it, some at its
 * node 0x45. The map is dimmed for most of the scene. death_effect_update_task draws the copy and updates the motion
 * and the particles every frame. */
#include "p8_motion.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern void shape_draw_work_reset_packet(P8Task *);
extern void death_effect_update_task(P8Task *);
extern void death_blade_spark_emitter_task(P8Task *);
extern u8 death_sync_par_to_bone45_cb[];
extern u8 death_aura_activate_cb[];
extern int g_effect_id;
extern P8Motion g_caster_motion_seq;
extern P8PObj g_death_particles[];
extern ColorTrack g_screen_flash;
extern P8Fade g_screen_fades[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 *g_caster_mdc;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_work_mem[];

void death_aura_nodes_init(void);
void death_target_apply_tex_and_mdc(void);
void effect_targets_init_field(int a0);
float effect_target_get_yaw(int a0);
void effect_target_get_pos(int a0, float *a1, int a2);
void effect_target_set_draw_en_effect(int a0, int a1);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_set_map_color_mod(int a0);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *a0);
void particle_mgr_init(void *a0, void *a1, void *a2, int a3);
void *particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float a6);
void simple_particle_pool_init(void *a0, int a1);
void effect_color_flash_start(void *a0, int a1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float a3, float a4);
void effect_sound_follower_start(P8SoundFollower *a0, void *a1, void *a2, int a3);

int dissolve_death_scene_init(void)
{
    u8 *base = g_work_mem;
    float v00[4];
    float dir;
    P8PppMgr *mgr;
    P8PObj *p;
    P8Task *t;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_caster_mdc = base + 0x150000;

    g_targets.chr = 0x14;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(-1, v00, 0);
    dir = effect_target_get_yaw(-1);

    p = &g_death_particles[0];
    particle_mgr_start(&g_particle_mgr, p, 3, 10, -1, 0, 0.06f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 30.0;

    p = &g_death_particles[1];
    particle_mgr_start(&g_particle_mgr, p, 3, 35, -1, 0, 0.06f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 30.0;

    p = &g_death_particles[2];
    particle_mgr_start(&g_particle_mgr, p, 1, 98, 0, death_sync_par_to_bone45_cb, 0.6f);
    p->offset.v.x += 500.0f;

    p = &g_death_particles[3];
    particle_mgr_start(&g_particle_mgr, p, 4, 118, -1, 0, 0.03f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 10.0f;
    p->offset.v.z -= 20.0f;

    p = &g_death_particles[4];
    particle_mgr_start(&g_particle_mgr, p, 5, 168, -1, 0, 0.52f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 20.0f;
    p->offset.v.z -= 5.0f;

    p = &g_death_particles[5];
    particle_mgr_start(&g_particle_mgr, p, 2, 208, 0, death_aura_activate_cb, 0.32f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 12.0f;
    p->offset.v.z -= 7.0f;

    death_target_apply_tex_and_mdc();
    effect_target_set_draw_en_effect(-1, 1);
    death_aura_nodes_init();

    g_dissolve_started = 0;
    g_dissolve_final_growth = 0;

    effect_sound_follower_start(&g_caster_sound_follower, &g_effect_oef2_data, g_caster_sound_cmds, 1);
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

    effect_screen_fade_gray_start(&g_screen_fades[0], 0x5A, 0, 1.0f, 0.45f);
    g_screen_fades[0].end[1] = 0.5f;
    effect_screen_fade_gray_start(&g_screen_fades[1], 0x5A, 0x15E, 0.45f, 1.0f);
    g_screen_fades[1].start[1] = 0.5f;

    effect_set_map_color_mod(1);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(death_blade_spark_emitter_task);
    t->arg.half[0] = 0;
    t->arg.half[1] = 0x19;
    effect_task_enqueue(t);

    t = effect_task_alloc(death_blade_spark_emitter_task);
    t->arg.half[0] = 0x3C;
    t->arg.half[1] = 0x1A;
    effect_task_enqueue(t);

    t = effect_task_alloc(death_blade_spark_emitter_task);
    t->arg.half[0] = 0x69;
    t->arg.half[1] = 0x0C;
    effect_task_enqueue(t);

    simple_particle_pool_init(base + 0x190000, 0x100);

    t = effect_task_alloc(death_effect_update_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
