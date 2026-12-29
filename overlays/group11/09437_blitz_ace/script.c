#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_partner_motion_seq;

extern void blitz_ace_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);

void blitz_ace_script_task(void *task)
{
    BlitzAceWork *w = g_scene_work;
    s32 script_done;
    s32 motion_done;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    script_done = effect_script_run(&g_scene_script);
    if (Sg_GetPause() != 0) {
        return;
    }
    motion_done = effect_motion_seq_update(&g_caster_motion_seq);
    effect_motion_seq_update(&g_partner_motion_seq);
    if (script_done == 0 || motion_done == 0) {
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
        copy_vec(&w->ballMatrix.r[3], &w->ballPosition);
        return;
    }
    w->finished = 1;
    blitz_ace_cleanup();
    effect_task_free(task);
}
