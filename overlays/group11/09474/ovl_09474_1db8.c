#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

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

void yojimbo_summon_script_task(void *a0) {
    u8 *s = g_scene;
    s32 r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(s + 0xB00, s + 0xC60);
        copy_vec(s + 0xB40, s + 0xC80);
        copy_vec(s + 0xB80, s + 0xCA0);
        copy_vec(s + 0xBC0, s + 0xCC0);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_daigoro_motion_seq);
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        *(s32 *)(s + 0xEDC) = 1;
        yojimbo_summon_scene_cleanup();
        effect_task_free(a0);
    }
}
