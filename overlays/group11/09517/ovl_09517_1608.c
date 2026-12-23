#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"

typedef struct {
    u8 pad000[0x390];
    u8 sub390[0x270];
    int w600;
    u8 pad604[0x24];
    int w628;
    u8 pad62C[0x24];
    int w650;
    int w654;
    int w658;
    int w65C;
    int w660;
    int w664;
} Obj9517;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void effect_task_terminate_after_delay(P8Task *);
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern Obj9517 *g_scene_work;
extern u8 *g_caster_mdc;
extern u8 g_effect_oef2_data[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_build_target_mdc_vram_3c00(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(void *);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_light_mgr_restore(void *);

void giga_graviton_script_task(P8Task *a0);
void giga_graviton_particles_task(P8Task *a0);
void giga_graviton_work_init(void);
void giga_graviton_cleanup(void);

int giga_graviton_scene_init(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_caster_mdc = base + 0x140000;
    g_scene_work = (Obj9517 *)(base + 0x1A0000);
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    giga_graviton_work_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_build_target_mdc_vram_3c00();
    effect_set_map_color_mod(1);

    task = effect_task_alloc(giga_graviton_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(g_scene_work->sub390);

    task = effect_task_alloc(giga_graviton_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void giga_graviton_script_task(P8Task *a0)
{
    Obj9517 *s1 = g_scene_work;
    int s0 = effect_script_run(&g_scene_script);
    int v1 = effect_motion_seq_update(&g_caster_motion_seq);

    if (s0 == 1 && v1 == 1) {
        s1->w664 = 1;
        giga_graviton_cleanup();
        effect_task_free(a0);
    }
}

void giga_graviton_particles_task(P8Task *a0)
{
    Obj9517 *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->w664 == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void giga_graviton_work_init(void)
{
    Obj9517 *v0 = g_scene_work;

    v0->w658 = 200;
    v0->w664 = 0;
    v0->w660 = 60;
    v0->w65C = 60;
    v0->w600 = 0;
    v0->w628 = 0;
    g_caster_motion_seq_done = 1;
    v0->w654 = 0;
    v0->w650 = 0;
}

void giga_graviton_cleanup(void)
{
    Obj9517 *s0 = g_scene_work;

    effect_motion_seq_end(&g_caster_motion_seq, 0);
    effect_light_mgr_restore(s0->sub390);
}
