#include "p8_motion.h"
#include "effect_script.h"
#include "particle_part_scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern PartScene9348 *D_01B0AB88;
extern u8 *D_01B0AB8C;
extern u8 *D_01B01A64;
extern EffectScript D_01B0AA88;
extern EffectScript D_01B0AAE8;
extern P8Motion D_01B0AB48;
extern P8Motion D_01B0AB68;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void func_01B02288(void);
extern void effect_task_free(void *);

void ifrit_summon_script_task(void *a0) {
    PartScene9348 *s = D_01B0AB88;
    s32 r;

    shape_draw_work_reset();
    D_01B01A64 = D_01B0AB8C;
    r = effect_script_run(&D_01B0AA88);
    effect_script_run(&D_01B0AAE8);
    if (r == 0) {
        copy_vec(s->vec1520, s->vec1560);
        effect_motion_seq_update(&D_01B0AB48);
        effect_motion_seq_update(&D_01B0AB68);
        effect_camera_update_all();
    } else {
        s->finished = 1;
        func_01B02288();
        effect_task_free(a0);
    }
}
