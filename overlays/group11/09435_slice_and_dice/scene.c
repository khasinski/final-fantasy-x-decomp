/* Effect 09435 (Slice & Dice): start of the scene and its two tasks. The effect script calls slice_dice_combo_update
 * every frame until all strikes are done: the caster runs to a target, strikes with particles and damage, slides on
 * past it and turns to the next. The order of the targets is drawn at random from their numbers of hits; some battle
 * maps and enemies have fixed ways for the run. The underwater version is 09492. */
#include "target_motion.h"
#include "shared/particle/particle_config.h"
#include "shared/script/effect_script.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern int g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern void *g_shape_packet_buf;
extern u8 g_work_mem[];

extern void MsEffectTerminate(int);
extern void slice_dice_init_state(void);
extern void slice_dice_restore_target_weights(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int particle_mgr_update(P8PppMgr *, void *);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern int effect_script_run(EffectScript *);
extern void *animated_particle_pool_init(void *, int);
extern int animated_particle_pool_get_active_count(void);

void slice_dice_script_task(P8Task *);
void slice_dice_particle_task(P8Task *);

int slice_dice_scene_start(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *particles = &g_particle_mgr;
    P8Task *t;

    g_ppp_packet_buf = base + 0x40000;
    g_particle_heap_buf = 0;
    g_shape_packet_buf = base + 0x140000;
    g_scene_work = (TargetScene *)(base + 0x190000);
    particles->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, base, 0x40000);
    slice_dice_init_state();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(slice_dice_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(base + 0x180000, 0x200);
    t = effect_task_alloc(slice_dice_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void slice_dice_script_task(P8Task *task)
{
    TargetScene *scene = g_scene_work;
    int scriptDone;
    int motionDone;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptDone = effect_script_run(&g_scene_script);
    motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    if (scriptDone != 0 && motionDone != 0) {
        scene->done = 1;
        slice_dice_restore_target_weights();
        effect_task_free(task);
    }
}

void slice_dice_particle_task(P8Task *task)
{
    TargetScene *scene = g_scene_work;
    int idle = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);

    if (idle == 1 && animated_particle_pool_get_active_count() == 0 && scene->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
