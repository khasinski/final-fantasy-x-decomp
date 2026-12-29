/* Effect 09517 (Giga-Graviton): init, the two tasks and the cleanup of the scene. The effect script starts a particle
 * at the caster, fades out all lights but one and draws a shell over the caster: a copy of its model with two
 * scrolling textures (uv_shell.c). After 150 frames the screen flashes, after 270 it fades to white, and at
 * frame 370, behind the white, all targets take the damage. The steps are in shell_lights.c. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "scene.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void effect_task_terminate_after_delay(P8Task *);
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern u8 g_effect_oef2_data[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_build_target_mdc_vram_3c00(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(LightMgr *);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_light_mgr_restore(LightMgr *);

void giga_graviton_script_task(P8Task *task);
void giga_graviton_particles_task(P8Task *task);
void giga_graviton_work_init(void);
void giga_graviton_cleanup(void);

int giga_graviton_scene_init(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *mgr;
    P8Task *task;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_caster_mdc = (MdcHdr *)(base + 0x140000);
    g_scene_work = (GigaGravitonWork *)(base + 0x1A0000);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    giga_graviton_work_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_build_target_mdc_vram_3c00();
    effect_set_map_color_mod(1);

    task = effect_task_alloc(giga_graviton_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(&g_scene_work->lights);

    task = effect_task_alloc(giga_graviton_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void giga_graviton_script_task(P8Task *task)
{
    GigaGravitonWork *w = g_scene_work;
    int scriptDone = effect_script_run(&g_scene_script);
    int motionDone = effect_motion_seq_update(&g_caster_motion_seq);

    if (scriptDone == 1 && motionDone == 1) {
        w->finished = 1;
        giga_graviton_cleanup();
        effect_task_free(task);
    }
}

void giga_graviton_particles_task(P8Task *task)
{
    GigaGravitonWork *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void giga_graviton_work_init(void)
{
    GigaGravitonWork *w = g_scene_work;

    w->shellFrames = 200;
    w->finished = 0;
    w->fadeFrames = 60;
    w->fadeDuration = 60;
    w->glows[0].remaining = 0;
    w->glows[1].remaining = 0;
    g_caster_motion_seq_done = 1;
    w->scroll[1] = 0.0f;
    w->scroll[0] = 0.0f;
}

void giga_graviton_cleanup(void)
{
    GigaGravitonWork *w = g_scene_work;

    effect_motion_seq_end(&g_caster_motion_seq, 0);
    effect_light_mgr_restore(&w->lights);
}
