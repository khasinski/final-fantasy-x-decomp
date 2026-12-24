#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

#include "../../types/Ovl09476Work.h"

extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern Ovl09476Work *g_scene;

extern void wakizashi_cleanup_stub(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int effect_script_run(EffectScript *);

void wakizashi_script_task(void *a0)
{
    Ovl09476Work *s1 = g_scene;
    int s0 = effect_script_run(&g_scene_script);
    int v0 = effect_motion_seq_update(&g_caster_motion_seq);

    if (s0 != 0 && v0 != 0) {
        s1->w3388 = 1;
        wakizashi_cleanup_stub();
        effect_task_free(a0);
    }
}
