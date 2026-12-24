#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "scene.h"
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_partner_motion_seq;

extern void blitz_ace_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);

void blitz_ace_script_task(void *a0)
{
    BlitzAceWork *w = g_scene_work;
    s32 s2;
    s32 s1;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s2 = effect_script_run(&g_scene_script);
    if (Sg_GetPause() != 0) {
        return;
    }
    s1 = effect_motion_seq_update(&g_caster_motion_seq);
    effect_motion_seq_update(&g_partner_motion_seq);
    if (s2 == 0 || s1 == 0) {
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
        copy_vec(&w->ballMatrix.r[3], &w->ballPosition);
        return;
    }
    w->finished = 1;
    blitz_ace_cleanup();
    effect_task_free(a0);
}
