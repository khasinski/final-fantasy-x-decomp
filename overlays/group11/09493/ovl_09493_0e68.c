#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vector_ops.h"
#include "scene.h"

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern void *g_shape_packet_buf;

extern void energy_rain_uw_cleanup_stub(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void energy_rain_script_task(void *task)
{
    EnergyRainWork *w = g_scene_work;
    int scriptDone;
    int motionDone;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptDone = effect_script_run(&g_scene_script);
    motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    if (scriptDone != 0 && motionDone != 0) {
        w->finished = 1;
        energy_rain_uw_cleanup_stub();
        effect_task_free(task);
    } else {
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
    }
}
