/* Effect 09394 (Metamorphosis, command 607F): start, tasks and end of the scene; the party is hidden while it runs.
 * The scene script dims and shakes the screen, draws a texture that scrolls over the model of the caster, lets motes
 * rise from five of its bones, starts particles at two more bones and at last brings the lights back. It applies no
 * damage. The other Metamorphosis (607E) is 09392. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"
#include "shell_resources.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern u8 *g_shape_packet_ptr;
extern int g_effect_id;
extern void *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];

extern void effect_build_target_mdc_vram_3c00(void);

void metamorphosis2_script_task(P8Task *task);
void metamorphosis2_particles_task(P8Task *);
void metamorphosis2_work_init(void);
void metamorphosis2_cleanup(void);

int metamorphosis2_scene_init(void)
{
    u8 *heap = g_work_mem;
    P8PppMgr *particles;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    g_caster_mdc = heap + 0x190000;
    g_scene_work = (Metamorphosis2Work *)(heap + 0x210000);
    particles = &g_particle_mgr;
    particles->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, heap, 0x40000);
    metamorphosis2_work_init();
    effect_build_target_mdc_vram_3c00();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(metamorphosis2_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(&g_scene_work->lightMgr);
    animated_particle_pool_init(heap + 0x1D0000, 0x800);

    task = effect_task_alloc(metamorphosis2_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void metamorphosis2_script_task(P8Task *task)
{
    Metamorphosis2Work *work = g_scene_work;
    int scriptDone;
    int motionDone;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptDone = effect_script_run(&g_scene_script);
    motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    if (scriptDone == 1 && motionDone == 1) {
        work->done = 1;
        metamorphosis2_cleanup();
        effect_task_free(task);
    }
}

void metamorphosis2_particles_task(P8Task *task)
{
    Metamorphosis2Work *work = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void metamorphosis2_work_init(void)
{
    Metamorphosis2Work *work = g_scene_work;

    effect_set_party_visible(0);
    work->casterPitch = 0.0f;
    work->casterYaw = effect_target_get_yaw(-1);
    work->casterRoll = 0.0f;
    work->casterRotW = 0.0f;
    effect_target_get_pos(-1, &work->casterPos, 3);
    work->done = 0;
    g_caster_motion_seq_done = 1;
}

void metamorphosis2_cleanup(void)
{
    effect_light_mgr_restore(&g_scene_work->lightMgr);
    effect_set_party_visible(1);
}
