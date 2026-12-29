#include "bahamut_summon_scene.h"
#include "shared/battle/effect_types.h"

extern BahamutSummonWork *g_scene_work;
void bahamut_summon_draw_fading_model(void);

void bahamut_summon_fading_model_task(P8Task *task)
{
    BahamutSummonWork *w = g_scene_work;

    if (w->fadeModelFrames > 0) {
        w->fadeModelFrames--;
    }
    bahamut_summon_draw_fading_model();
}
