#include "p8_motion.h"
#include "effect_script.h"
#include "particle_part_scene.h"
#include "vu0.h"
#include "p8_api.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern PartScene9348 *g_scene_work;
extern u8 *g_shape_packet_buf;
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;

extern void effect_camera_free_thunk(void);

void ifrit_summon_script_task(P8Task *a0) {
    PartScene9348 *s = g_scene_work;
    s32 r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(s->vec1520, s->vec1560);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        s->finished = 1;
        effect_camera_free_thunk();
        effect_task_free(a0);
    }
}
