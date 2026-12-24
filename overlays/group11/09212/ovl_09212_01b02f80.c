#include "scene.h"

extern BahamutSummonWork *g_scene_work;
void bahamut_summon_draw_fading_model(void);

void bahamut_summon_fading_model_task(void)
{
    BahamutSummonWork *w = g_scene_work;

    if (w->fadeModelFrames > 0) {
        w->fadeModelFrames--;
    }
    bahamut_summon_draw_fading_model();
}
