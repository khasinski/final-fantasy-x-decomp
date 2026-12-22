#include "effect_script.h"
#include "vu0.h"

extern SceneWork *g_state_db20;
extern void *g_sym_db2c;
extern void *g_sym_0cb4;
extern EffectScript g_sym_da20;
extern EffectScript g_sym_da80;
extern u8 g_sym_dae0[];
extern u8 g_sym_db00[];

extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern void effect_motion_seq_update(void *);
extern void effect_camera_update_all(void);
extern void g_fn_42c0(void);
extern void effect_task_free(void *);

void PAIRED_STEP(void *a0)
{
    SceneWork *st = g_state_db20;
    int r;

    shape_draw_work_reset();
    g_sym_0cb4 = g_sym_db2c;
    r = effect_script_run(&g_sym_da20);
    effect_script_run(&g_sym_da80);
    if (r == 0) {
        {
            u_long128 *dst = &st->scene.transforms[0].r[3].q;
            u_long128 *src = &st->scene.poses[0].position.q;
            MMI_COPY_VEC_A3(dst, src);
        }
        {
            u_long128 *dst = &st->scene.transforms[1].r[3].q;
            u_long128 *src = &st->scene.poses[1].position.q;
            MMI_COPY_VEC_A3(dst, src);
        }
        effect_motion_seq_update(g_sym_dae0);
        effect_motion_seq_update(g_sym_db00);
        effect_camera_update_all();
    } else {
        st->finished = 1;
        g_fn_42c0();
        effect_task_free(a0);
    }
}
