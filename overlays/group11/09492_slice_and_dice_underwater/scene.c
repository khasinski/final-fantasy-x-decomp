/* Effect 09492 (Slice & Dice, underwater): init and the two tasks of the scene. The caster dashes past the targets
 * and hits one of them on each pass; the order of the hits is random, their number per target is fixed before.
 * combo_update.c is the state machine of the dashes, dash_path.c finds the way past the target. In three
 * battle scenes and against one model fixed way points replace it. 09435 is the version above water. */
#include "scene.h"
#include "shared/particle/particle_config.h"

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
extern void slice_dice_uw_init_state(void);
extern void slice_dice_restore_target_weights(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(P8Task *);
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
    g_scene = (TargetScene *)(base + 0x190000);
    particles->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, base, 0x40000);
    slice_dice_uw_init_state();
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
    TargetScene *scene = g_scene;
    int scriptDone;
    int motionDone;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptDone = effect_script_run(&g_scene_script);
    motionDone = effect_motion_seq_update(&g_motion_seq);
    if (scriptDone != 0 && motionDone != 0) {
        scene->done = 1;
        slice_dice_restore_target_weights();
        effect_task_free(task);
    }
}

void slice_dice_particle_task(P8Task *task)
{
    TargetScene *scene = g_scene;
    int idle = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);

    if (idle == 1 && animated_particle_pool_get_active_count() == 0 && scene->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
