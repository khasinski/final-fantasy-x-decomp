#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *D_01B010B4;
extern EffectScript D_01B0A340;
extern EffectScript D_01B0A3A0;
extern P8Motion D_01B0A400;
extern P8Motion D_01B0A420;
extern P8Motion D_01B0A440;
extern P8Motion D_01B0A460;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void yojimbo_summon_scene_cleanup(void);

void yojimbo_summon_script_task(void *a0) {
    u8 *s = D_01B0A480;
    s32 r;

    shape_draw_work_reset();
    D_01B010B4 = D_01B0A484;
    r = effect_script_run(&D_01B0A340);
    effect_script_run(&D_01B0A3A0);
    if (r == 0) {
        copy_vec(s + 0xB00, s + 0xC60);
        copy_vec(s + 0xB40, s + 0xC80);
        copy_vec(s + 0xB80, s + 0xCA0);
        copy_vec(s + 0xBC0, s + 0xCC0);
        effect_motion_seq_update(&D_01B0A400);
        effect_motion_seq_update(&D_01B0A420);
        effect_motion_seq_update(&D_01B0A440);
        effect_motion_seq_update(&D_01B0A460);
        effect_camera_update_all();
    } else {
        *(s32 *)(s + 0xEDC) = 1;
        yojimbo_summon_scene_cleanup();
        effect_task_free(a0);
    }
}
