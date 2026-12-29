#include "shared/script/effect_script.h"
#include "scene.h"

extern EffectScript g_scene_script;

int effect_script_run(EffectScript *);
s8 Sg_GetPause(void);
int effect_motion_seq_update(P8Motion *m);
void effect_clear_pause(void);

void tornado_script_task(P8Task *task)
{
    SceneWork_09441 *work = g_scene;
    int scriptDone = effect_script_run(&g_scene_script);

    if (Sg_GetPause() == 0) {
        int r = effect_motion_seq_update(&g_caster_motion_seq);
        if (scriptDone != 0 && r != 0) {
            work->ready = 1;
            effect_clear_pause();
            effect_task_free(task);
        }
    }
}
