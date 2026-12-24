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
    s32 r1;
    s32 r2;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r1 = effect_script_run(&g_scene_script);
    r2 = effect_motion_seq_update(&g_caster_motion_seq);
    if (r1 != 0 && r2 != 0) {
        w->finished = 1;
        energy_rain_clear_caster_mtx();
        effect_task_free(task);
    } else {
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
    }
}
