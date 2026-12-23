#include "p8_motion.h"
#include "effect_script.h"
#include "triangle_scene.h"

extern void *D_01B00834;
extern int D_01B09F18;
extern u8 D_01B09F20[];
extern void *D_01B09F64;
extern EffectScript D_01B09F68;
extern EffectScript D_01B09FC8;
extern P8Motion D_01B0A028;
extern P8Motion D_01B0A048;
extern void *D_01B0A06C;

extern void MsEffectTerminate(int);
extern void kozuka_dispose_props(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void kozuka_script_task(SceneTask *task)
{
    TriangleScene *s = D_01B0A068;
    int r0, r1;

    shape_draw_work_reset();
    D_01B00834 = D_01B0A06C;
    r0 = effect_script_run(&D_01B09F68);
    effect_script_run(&D_01B09FC8);
    r1 = effect_motion_seq_update(&D_01B0A028);
    effect_motion_seq_update(&D_01B0A048);
    if (r0 != 0 && r1 != 0) {
        s->ready = 1;
        kozuka_dispose_props();
        effect_task_free(task);
    }
}

void kozuka_particle_task(SceneTask *task)
{
    TriangleScene *s = D_01B0A068;

    if (particle_mgr_update(D_01B09F20, D_01B09F64) == 1 && s->ready == 1) {
        MsEffectTerminate(D_01B09F18);
    }
}
