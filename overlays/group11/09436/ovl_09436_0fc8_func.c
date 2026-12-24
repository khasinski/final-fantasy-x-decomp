#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "scene.h"
#include "vector_ops.h"

extern u8 *g_shape_packet_buf;
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void energy_rain_clear_caster_mtx(void);
extern void effect_task_free(void *);

void energy_rain_script_task(P8Task *task) {
    EnergyRainWork *w = g_scene_work;
    s32 script_done;
    s32 motion_done;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    script_done = effect_script_run(&g_scene_script);
    motion_done = effect_motion_seq_update(&g_caster_motion_seq);
    if (script_done != 0 && motion_done != 0) {
        w->finished = 1;
        energy_rain_clear_caster_mtx();
        effect_task_free(task);
    } else {
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
    }
}
