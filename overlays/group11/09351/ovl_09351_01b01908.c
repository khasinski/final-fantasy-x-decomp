#include "p8_motion.h"
#include "effect_script.h"
#include "model_particle_scene.h"

extern void *D_01B01404;
extern int D_01B0D6B0;
extern u8 D_01B0D6B8[];
extern void *D_01B0E7A4;
extern EffectScript D_01B0E7A8;
extern P8Motion D_01B0E808;
extern ParticleScene9351 *D_01B0E828;
extern void *D_01B0E830;
extern void *D_01B0E834;

extern void MsEffectTerminate(int);
extern void hellfire_camera_free(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void hellfire_script_task(P8Task *a0)
{
    ParticleScene9351 *s = D_01B0E828;

    shape_draw_work_reset();
    D_01B01404 = D_01B0E834;
    D_01B0E830 = D_01B0E7A4;
    if (effect_script_run(&D_01B0E7A8) == 0) {
        effect_motion_seq_update(&D_01B0E808);
        effect_camera_update_all();
    } else if (s->finished == 1) {
        s->acknowledged = 1;
        hellfire_camera_free();
        effect_task_free(a0);
    }
}

void hellfire_particle_task(P8Task *task)
{
    ParticleScene9351 *s = D_01B0E828;

    if (particle_mgr_update(D_01B0D6B8, D_01B0E830) == 1 && s->acknowledged == 1) {
        MsEffectTerminate(D_01B0D6B0);
    }
}
