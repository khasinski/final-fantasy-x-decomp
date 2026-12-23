#include "p8_motion.h"
#include "effect_script.h"
#include "triangle_scene.h"

extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_unused_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_caster_prop_motion_seq;
extern void *g_shape_packet_buf;

extern void MsEffectTerminate(int);
extern void kozuka_dispose_props(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void kozuka_script_task(SceneTask *task)
{
    TriangleScene *s = g_scene;
    int r0, r1;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r0 = effect_script_run(&g_scene_script);
    effect_script_run(&g_unused_script);
    r1 = effect_motion_seq_update(&g_caster_motion_seq);
    effect_motion_seq_update(&g_caster_prop_motion_seq);
    if (r0 != 0 && r1 != 0) {
        s->ready = 1;
        kozuka_dispose_props();
        effect_task_free(task);
    }
}

void kozuka_particle_task(SceneTask *task)
{
    TriangleScene *s = g_scene;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s->ready == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
