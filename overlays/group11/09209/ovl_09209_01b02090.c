#include "vu0.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

extern u8 *D_01B0BD58;
extern void *D_01B0BD60;
extern void *D_01B01054;
extern EffectScript D_01B0BC78;
extern EffectScript D_01B0BCD8;
extern P8Motion D_01B0BD38;

extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void diamond_dust_scene_cleanup(void);
extern void effect_task_free(void *);

void diamond_dust_script_task(void *a0)
{
    u8 *s1 = D_01B0BD58;
    int r;

    shape_draw_work_reset();
    D_01B01054 = D_01B0BD60;
    r = effect_script_run(&D_01B0BC78);
    effect_script_run(&D_01B0BCD8);
    if (r == 0) {
        MMI_COPY_VEC_A3(s1 + 0x9B0, s1 + 0x9D0);
        effect_motion_seq_update(&D_01B0BD38);
        effect_camera_update_all();
    } else {
        *(int *)(s1 + 0x62B0) = 1;
        diamond_dust_scene_cleanup();
        effect_task_free(a0);
    }
}
