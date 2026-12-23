#include "effect_script.h"
#include "scene.h"

extern EffectScript D_01B09328;

int effect_script_run(EffectScript *);
int Sg_GetPause(void);
int effect_motion_seq_update(P8Motion *a0);
void effect_clear_pause(void);

void tornado_script_task(P8Task *a0)
{
    SceneWork_09441 *s1 = D_01B093A8;
    int s0 = effect_script_run(&D_01B09328);

    if (Sg_GetPause() == 0) {
        int r = effect_motion_seq_update(&D_01B09388);
        if (s0 != 0 && r != 0) {
            s1->ready = 1;
            effect_clear_pause();
            effect_task_free(a0);
        }
    }
}
