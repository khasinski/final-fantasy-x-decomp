#include "common.h"

typedef struct Ovl09212Work_09212 {
    u8 pad00[0x31D0];
    int w31D0;
} Ovl09212Work_09212;

extern Ovl09212Work_09212 *g_scene_work;
void bahamut_summon_draw_fading_model(void);

void bahamut_summon_fading_model_task(void)
{
    Ovl09212Work_09212 *w = g_scene_work;

    if (w->w31D0 > 0) {
        w->w31D0--;
    }
    bahamut_summon_draw_fading_model();
}
