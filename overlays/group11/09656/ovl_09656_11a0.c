#include "p8_motion.h"
#include "effect_script.h"
#include "model_particle_scene.h"
#include "vu0.h"

extern ParticleScene9607 *D_01B0A988;
extern u8 *D_01B0A990;
extern u8 *D_01B00D64;
extern EffectScript D_01B0A8A8;
extern EffectScript D_01B0A908;
extern P8Motion D_01B0A968;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void func_01B01D88(void);
extern void effect_task_free(P8Task *);

void dark_hellfire_script_task(P8Task *a0) {
    ParticleScene9607 *s1 = D_01B0A988;
    s32 s0;

    shape_draw_work_reset();
    D_01B00D64 = D_01B0A990;
    s0 = effect_script_run(&D_01B0A8A8);
    effect_script_run(&D_01B0A908);
    if (s0 == 0) {
        RestoreParticleSource(s1);
        effect_motion_seq_update(&D_01B0A968);
        effect_camera_update_all();
    } else {
        s1->finished = 1;
        func_01B01D88();
        effect_task_free(a0);
    }
}
