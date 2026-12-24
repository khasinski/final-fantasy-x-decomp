/* Effect 09360: scene in which the caster vanishes; no command uses it. An effect script lets the colour of the
 * caster flash, starts a white flash and then bursts of small animated particles beside the caster. Near the end the
 * caster is brightened, fades to transparent and is made invisible. The map is dimmed to half brightness for the
 * whole scene. The callbacks and particle functions are in the other two files. */
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "scene.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern u8 g_brighten_particle_sound_cmds[];
extern u8 g_fade_out_particle_sound_cmds[];
extern EffectScriptWord g_scene_script_code[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern u8 *g_shape_packet_ptr;
extern void effect_task_terminate_after_delay(P8Task *);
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

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern void particle_mgr_start(void *, void *, float, int, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern void effect_se_play(void *, int, int, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void spark_death_ambient_sparks_task(P8Task *);
extern void spark_death_brighten_target(void);
extern void spark_death_fade_out_cb(void);

void spark_death_script_task(P8Task *);
void spark_death_particles_task(P8Task *a0);

int spark_death_scene_init(void)
{
    u8 *s4 = g_work_mem;
    P8PppMgr *s1;
    P8PObj *s3;
    u8 *p1;
    u8 *p2;
    SparkDeathWork *obj;
    P8Task *task;
    float fs0;

    g_particle_heap_buf = s4;
    g_ppp_packet_buf = s4 + 0x40000;
    g_shape_packet_buf = s4 + 0x140000;
    g_targets.chr = 0x14;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    s1 = &g_particle_mgr;
    s1->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s1, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    fs0 = effect_target_get_yaw(-1);
    s3 = &g_particles[1];
    particle_mgr_start(s1, s3, 0.3f, 1, 0xB9, 0x78, spark_death_brighten_target);
    effect_target_get_pos(-1, &s3->trans.v.x, 3);
    s3->trans.v.y -= 0.5f;
    s3->rot.v.y = fs0;
    p1 = s4 + 0x180130;
    effect_sound_seq_init(p1, g_effect_oef2_data, g_brighten_particle_sound_cmds);
    s3->attachment = p1;

    s3 = &g_particles[0];
    particle_mgr_start(s1, s3, 0.5f, 0, 0x131, 0x3C, spark_death_fade_out_cb);
    effect_target_get_pos(-1, &s3->trans.v.x, 0);
    {
        float f2 = fs0 + 3.1415927410125732f;
        if (f2 > 3.1415927410125732f) {
            f2 -= 6.2831854820251465f;
        } else if (f2 < -3.1415927410125732f) {
            f2 += 6.2831854820251465f;
        }
        s3->rot.v.y = f2;
    }
    s3->trans.v.y -= 5.0f;
    p2 = s4 + 0x180170;
    effect_sound_seq_init(p2, g_effect_oef2_data, g_fade_out_particle_sound_cmds);
    s3->attachment = p2;

    obj = (SparkDeathWork *)(s4 + 0x180000);
    g_scene_work = obj;
    effect_screen_fade_gray_start(&obj->fades[0], 0x40, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&obj->fades[1], 0x34, 0x1C7, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_se_play(g_effect_oef2_data, 0, 0x40, 0x100);
    effect_se_play(g_effect_oef2_data, 1, 0x40, 0x100);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    task = effect_task_alloc(spark_death_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(s4 + 0x170000, 0x200);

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
    SparkDeathWork *s0 = g_scene_work;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0->scriptDone = effect_script_run(&g_scene_script);
    s0->motionDone = effect_motion_seq_update(&g_caster_motion_seq);
}

void spark_death_particles_task(P8Task *a0)
{
    SparkDeathWork *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->motionDone == 1 && s0->scriptDone == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
