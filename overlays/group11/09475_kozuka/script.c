#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "knife_attachment.h"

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

void kozuka_script_task(P8Task *task)
{
    TriangleScene *scene = g_scene;
    int script_done, motion_done;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    script_done = effect_script_run(&g_scene_script);
    effect_script_run(&g_unused_script);
    motion_done = effect_motion_seq_update(&g_caster_motion_seq);
    effect_motion_seq_update(&g_caster_prop_motion_seq);
    if (script_done != 0 && motion_done != 0) {
        scene->ready = 1;
        kozuka_dispose_props();
        effect_task_free(task);
    }
}

void kozuka_particle_task(P8Task *task)
{
    TriangleScene *scene = g_scene;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && scene->ready == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
