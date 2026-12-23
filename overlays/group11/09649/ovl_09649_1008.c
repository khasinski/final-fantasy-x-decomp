#include "p8_motion.h"
#include "effect_script.h"
#include "model_particle_scene.h"
#include "externs.h"

extern u8 *D_01B00B04;
extern EffectScript D_01B0B178;
extern P8Motion D_01B0B1D8;
extern ParticleScene9649 *D_01B0B1F8;
extern u8 *D_01B0B200;

extern void func_01B01CE0(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern s32 effect_script_run(EffectScript *);

void hellfire_script_task(P8Task *a0)
{
    ParticleScene9649 *s0 = D_01B0B1F8;

    shape_draw_work_reset();
    D_01B00B04 = D_01B0B204;
    D_01B0B200 = D_01B0B174;
    if (effect_script_run(&D_01B0B178) == 0) {
        effect_motion_seq_update(&D_01B0B1D8);
        effect_camera_update_all();
    } else if (s0->finished == 1) {
        s0->acknowledged = 1;
        func_01B01CE0();
        effect_task_free(a0);
    }
}
