#include "p8_motion.h"
#include "effect_script.h"
#include "scene.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void *D_01B00BC4;
extern EffectScript D_01B09028;
extern EffectScript D_01B09088;
extern P8Motion D_01B090E8;
extern P8Motion D_01B09108;
extern P8Motion D_01B09128;
extern Scene9642 *D_01B09148;
extern void *D_01B0914C;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void shiva_summon_short_script_task(P8Task *a0)
{
    Scene9642 *w = D_01B09148;
    int r;

    shape_draw_work_reset();
    D_01B00BC4 = D_01B0914C;
    r = effect_script_run(&D_01B09028);
    effect_script_run(&D_01B09088);
    if (r == 0) {
        copy_vec4_a3(w->transforms[0].r[3].f, w->poses[0].position.f);
        copy_vec4_a3(w->transforms[1].r[3].f, w->poses[1].position.f);
        copy_vec4_a3(w->transforms[2].r[3].f, w->poses[2].position.f);
        effect_motion_seq_update(&D_01B090E8);
        effect_motion_seq_update(&D_01B09108);
        effect_motion_seq_update(&D_01B09128);
        effect_camera_update_all();
    } else {
        w->finished = 1;
        effect_task_free(a0);
    }
}
