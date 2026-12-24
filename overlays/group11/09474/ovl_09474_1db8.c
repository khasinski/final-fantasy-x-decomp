#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vector_ops.h"
#include "yojimbo_scene.h"
#include "externs.h"

extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_daigoro_motion_seq;
extern P8Motion g_gate_motion_seq;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void yojimbo_summon_scene_cleanup(void);

void yojimbo_summon_script_task(P8Task *task) {
    YojimboWork *w = g_scene;
    s32 scriptDone;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptDone = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (scriptDone == 0) {
        copy_vec(&w->yunaMatrix.r[3], &w->yunaPosition);
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
        copy_vec(&w->daigoroMatrix.r[3], &w->daigoroPosition);
        copy_vec(&w->gateMatrix.r[3], &w->gatePosition);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_daigoro_motion_seq);
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        w->finished = 1;
        yojimbo_summon_scene_cleanup();
        effect_task_free(task);
    }
}
