#include "p8_motion.h"
#include "effect_script.h"
#include "three_pass_mesh_state.h"
#include "vu0.h"

extern s32 D_01B00D54;
extern EffectScript D_01B0BF90;
extern EffectScript D_01B0BFF0;
extern P8Motion D_01B0C050;
extern P8Motion D_01B0C070;
extern P8Motion D_01B0C090;
extern MeshEffect09630 *D_01B0C0B0;
extern s32 D_01B0C0B4;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void effect_screen_fade_gray_start(P8Fade *, s32, s32, float, float);
extern void dark_shiva_summon_scene_cleanup(void);
extern void effect_task_free(void *);

void dark_shiva_summon_script_task(void *s2) {
    MeshEffect09630 *s1 = D_01B0C0B0;
    s32 s0;

    shape_draw_work_reset();
    D_01B00D54 = D_01B0C0B4;
    s0 = effect_script_run(&D_01B0BF90);
    effect_script_run(&D_01B0BFF0);
    if (s0 == 0) {
        MMI_COPY_VEC_A3(s1->transforms[0].r[3].f, s1->poses[0].position.f);
        MMI_COPY_VEC_A3(s1->transforms[1].r[3].f, s1->poses[1].position.f);
        MMI_COPY_VEC_A3(s1->transforms[2].r[3].f, s1->poses[2].position.f);
        effect_motion_seq_update(&D_01B0C050);
        effect_motion_seq_update(&D_01B0C070);
        effect_motion_seq_update(&D_01B0C090);
        effect_camera_update_all();
    } else {
        effect_screen_fade_gray_start(&s1->fades[1], 1, 0, 0.5f, 1.0f);
        s1->finished = 1;
        dark_shiva_summon_scene_cleanup();
        effect_task_free(s2);
    }
}
