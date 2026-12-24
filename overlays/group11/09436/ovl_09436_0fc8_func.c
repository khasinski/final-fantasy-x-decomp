#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *g_scene_work;
extern u8 *g_shape_packet_buf;
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void energy_rain_clear_caster_mtx(void);
extern void effect_task_free(void *);

void energy_rain_script_task(void *a0) {
    u8 *s = g_scene_work;
    s32 r1;
    s32 r2;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r1 = effect_script_run(&g_scene_script);
    r2 = effect_motion_seq_update(&g_caster_motion_seq);
    if (r1 != 0 && r2 != 0) {
        *(s32 *)(s + 0x54C8) = 1;
        energy_rain_clear_caster_mtx();
        effect_task_free(a0);
    } else {
        copy_vec(s + 0xD40, s + 0xF60);
    }
}
