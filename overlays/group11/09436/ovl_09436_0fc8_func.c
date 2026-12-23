#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *D_01B09358;
extern u8 *D_01B0935C;
extern u8 *D_01B00B04;
extern EffectScript D_01B092D8;
extern P8Motion D_01B09338;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void energy_rain_clear_caster_mtx(void);
extern void effect_task_free(void *);

void energy_rain_script_task(void *a0) {
    u8 *s = D_01B09358;
    s32 r1;
    s32 r2;

    shape_draw_work_reset();
    D_01B00B04 = D_01B0935C;
    r1 = effect_script_run(&D_01B092D8);
    r2 = effect_motion_seq_update(&D_01B09338);
    if (r1 != 0 && r2 != 0) {
        *(s32 *)(s + 0x54C8) = 1;
        energy_rain_clear_caster_mtx();
        effect_task_free(a0);
    } else {
        copy_vec(s + 0xD40, s + 0xF60);
    }
}
