/* Effect 09360: scene in which the caster vanishes; no command uses it. An effect script lets the colour of the
 * caster flash, starts a white flash and then bursts of small animated particles beside the caster. Near the end the
 * caster is brightened, fades to transparent and is made invisible. The map is dimmed to half brightness for the
 * whole scene. The callbacks and particle functions are in the other two files. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "scene.h"
#include "shared/battle/effect_api.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern u8 g_brighten_particle_sound_cmds[];
extern u8 g_fade_out_particle_sound_cmds[];
extern EffectScriptWord g_scene_script_code[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern u8 *g_shape_packet_ptr;
extern int g_effect_id;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern u8 *g_shape_packet_buf;
extern SparkDeathWork *g_scene_work;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_particles[2];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];

extern void spark_death_ambient_sparks_task(P8Task *);
extern void spark_death_brighten_target(void);
extern void spark_death_fade_out_cb(P8PObj *);

void spark_death_script_task(P8Task *);
void spark_death_particles_task(P8Task *task);

int spark_death_scene_init(void)
{
    u8 *heap = g_work_mem;
    P8PppMgr *particles;
    P8PObj *particle;
    u8 *brightenSound;
    u8 *fadeOutSound;
    SparkDeathWork *work;
    P8Task *task;
    float yaw;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    g_targets.chr = 0x14;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    particles = &g_particle_mgr;
    particles->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    yaw = effect_target_get_yaw(-1);
    particle = &g_particles[1];
    particle_mgr_start(particles, particle, 1, 0.3f, 0xB9, 0x78, spark_death_brighten_target);
    effect_target_get_pos(-1, &particle->trans.v.x, 3);
    particle->trans.v.y -= 0.5f;
    particle->rot.v.y = yaw;
    brightenSound = heap + 0x180130;
    effect_sound_seq_init(brightenSound, g_effect_oef2_data, g_brighten_particle_sound_cmds);
    particle->attachment = brightenSound;

    particle = &g_particles[0];
    particle_mgr_start(particles, particle, 0, 0.5f, 0x131, 0x3C, spark_death_fade_out_cb);
    effect_target_get_pos(-1, &particle->trans.v.x, 0);
    {
        float f2 = yaw + 3.1415927410125732f;
        if (f2 > 3.1415927410125732f) {
            f2 -= 6.2831854820251465f;
        } else if (f2 < -3.1415927410125732f) {
            f2 += 6.2831854820251465f;
        }
        particle->rot.v.y = f2;
    }
    particle->trans.v.y -= 5.0f;
    fadeOutSound = heap + 0x180170;
    effect_sound_seq_init(fadeOutSound, g_effect_oef2_data, g_fade_out_particle_sound_cmds);
    particle->attachment = fadeOutSound;

    work = (SparkDeathWork *)(heap + 0x180000);
    g_scene_work = work;
    effect_screen_fade_gray_start(&work->fades[0], 1.0f, 0.5f, 0x40, 0);
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 0x34, 0x1C7);
    effect_set_map_color_mod(1);
    effect_se_play(g_effect_oef2_data, 0, 0x40, 0x100);
    effect_se_play(g_effect_oef2_data, 1, 0x40, 0x100);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    task = effect_task_alloc(spark_death_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(heap + 0x170000, 0x200);

    task = effect_task_alloc(spark_death_ambient_sparks_task);
    task->arg.value = 0xA0;
    effect_task_enqueue(task);

    task = effect_task_alloc(spark_death_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void spark_death_script_task(P8Task *task)
{
    SparkDeathWork *work = g_scene_work;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    work->scriptDone = effect_script_run(&g_scene_script);
    work->motionDone = effect_motion_seq_update(&g_caster_motion_seq);
}

void spark_death_particles_task(P8Task *task)
{
    SparkDeathWork *work = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->motionDone == 1 && work->scriptDone == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
