#include "p8_motion.h"
#include "effect_script.h"
#include "particle_part_scene.h"
#include "externs.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern PartScene9612 *D_01B0A568;
extern u8 *D_01B01874;
extern EffectScript D_01B0A488;
extern EffectScript D_01B0A4E8;
extern P8Motion D_01B0A548;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void func_01B02010(void);
extern void effect_task_free(void *);

void dark_ifrit_summon_script_task(void *a0) {
    PartScene9612 *s = D_01B0A568;
    s32 r;

    shape_draw_work_reset();
    D_01B01874 = D_01B0A56C;
    r = effect_script_run(&D_01B0A488);
    effect_script_run(&D_01B0A4E8);
    if (r == 0) {
        MMI_COPY_VEC_A3(s->vec14E0, s->vec1500);
        effect_motion_seq_update(&D_01B0A548);
        effect_camera_update_all();
    } else {
        s->finished = 1;
        func_01B02010();
        effect_task_free(a0);
    }
}
