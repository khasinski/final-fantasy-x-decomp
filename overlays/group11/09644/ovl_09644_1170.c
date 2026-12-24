#include "vector_ops.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "yojimbo_scene.h"
#include "externs.h"

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;

extern void yojimbo_summon_short_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void yojimbo_summon_short_script_task(P8Task *task)
{
    YojimboWork *work = g_scene;
    int done;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    done = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (done == 0) {
        copy_vec(&work->yunaMatrix.r[3], &work->yunaPosition);
        copy_vec(&work->casterMatrix.r[3], &work->casterPosition);
        copy_vec(&work->daigoroMatrix.r[3], &work->daigoroPosition);
        copy_vec(&work->gateMatrix.r[3], &work->gatePosition);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        work->finished = 1;
        yojimbo_summon_short_scene_cleanup();
        effect_task_free(task);
    }
}
