#include "p8_motion.h"
#include "effect_script.h"
#include "particle_part_scene.h"
#include "externs.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern PartScene9612 *g_scene_work;
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_free_thunk(void);
extern void effect_task_free(void *);

void dark_ifrit_summon_script_task(void *a0) {
    PartScene9612 *s = g_scene_work;
    s32 r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        MMI_COPY_VEC_A3(s->vec14E0, s->vec1500);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        s->finished = 1;
        effect_camera_free_thunk();
        effect_task_free(a0);
    }
}
