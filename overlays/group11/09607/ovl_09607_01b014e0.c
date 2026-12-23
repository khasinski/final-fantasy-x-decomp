#include "p8_motion.h"
#include "effect_script.h"
#include "model_particle_scene.h"
#include "vu0.h"

extern ParticleScene9607 *D_01B0BC98;
extern u32 D_01B0BCA0;
extern u32 D_01B010A4;
extern EffectScript D_01B0BBB8;
extern EffectScript D_01B0BC18;
extern P8Motion D_01B0BC78;
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void func_01B020C8(void);
extern void effect_task_free(P8Task *);

void dark_hellfire_script_task(P8Task *a0)
{
    ParticleScene9607 *s1 = D_01B0BC98;
    int s0;

    shape_draw_work_reset();
    D_01B010A4 = D_01B0BCA0;
    s0 = effect_script_run(&D_01B0BBB8);
    effect_script_run(&D_01B0BC18);
    if (s0 == 0) {
        RestoreParticleSource(s1);
        effect_motion_seq_update(&D_01B0BC78);
        effect_camera_update_all();
    } else {
        s1->finished = 1;
        func_01B020C8();
        effect_task_free(a0);
    }
}
