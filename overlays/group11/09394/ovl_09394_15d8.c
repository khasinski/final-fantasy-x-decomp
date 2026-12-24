/* Effect 09394 (Metamorphosis, command 607F): start, tasks and end of the scene; the party is hidden while it runs.
 * The scene script dims and shakes the screen, draws a texture that scrolls over the model of the caster, lets motes
 * rise from five of its bones, starts particles at two more bones and at last brings the lights back. It applies no
 * damage. The other Metamorphosis (607E) is 09392. */
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"

typedef struct {
    u8 pad000[0x980];
    int w980;
    float f984;
    int w988;
    int w98C;
    u8 sub990[0x2A0];
    u8 subC30[0x28C];
    int wEBC;
} Obj9394;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern u8 *g_shape_packet_ptr;
extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern int g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern Obj9394 *g_scene_work;
extern u8 *g_caster_mdc;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_build_target_mdc_vram_3c00(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(void *);
extern void animated_particle_pool_init(void *, int);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
extern void effect_set_party_visible(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_light_mgr_restore(void *);

void metamorphosis2_script_task(P8Task *a0);
void metamorphosis2_particles_task(P8Task *);
void metamorphosis2_work_init(void);
void metamorphosis2_cleanup(void);

int metamorphosis2_scene_init(void)
{
    u8 *s1 = g_work_mem;
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s1 + 0x40000;
    g_shape_packet_buf = s1 + 0x140000;
    g_caster_mdc = s1 + 0x190000;
    g_scene_work = (Obj9394 *)(s1 + 0x210000);
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, s1, 0x40000);
    metamorphosis2_work_init();
    effect_build_target_mdc_vram_3c00();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(metamorphosis2_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(g_scene_work->subC30);
    animated_particle_pool_init(s1 + 0x1D0000, 0x800);

    task = effect_task_alloc(metamorphosis2_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void metamorphosis2_script_task(P8Task *a0)
{
    Obj9394 *s1 = g_scene_work;
    int s0;
    int v1;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0 = effect_script_run(&g_scene_script);
    v1 = effect_motion_seq_update(&g_caster_motion_seq);
    if (s0 == 1 && v1 == 1) {
        s1->wEBC = 1;
        metamorphosis2_cleanup();
        effect_task_free(a0);
    }
}

void metamorphosis2_particles_task(P8Task *task)
{
    Obj9394 *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->wEBC == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void metamorphosis2_work_init(void)
{
    Obj9394 *s0 = g_scene_work;

    effect_set_party_visible(0);
    s0->w980 = 0;
    s0->f984 = effect_target_get_yaw(-1);
    s0->w988 = 0;
    s0->w98C = 0;
    effect_target_get_pos(-1, s0->sub990, 3);
    s0->wEBC = 0;
    g_caster_motion_seq_done = 1;
}

void metamorphosis2_cleanup(void)
{
    effect_light_mgr_restore(g_scene_work->subC30);
    effect_set_party_visible(1);
}
