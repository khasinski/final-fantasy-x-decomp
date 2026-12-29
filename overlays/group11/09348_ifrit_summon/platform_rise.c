#include "particle_part_scene.h"
#include "shared/battle/effect_api.h"

extern PartScene9348 *g_scene_work;
extern u8 g_platform_rise_y_offsets[];

/* Lifts the two sides of the platform (objects 3 and 5), and the three heights that follow it along the height table. */
void ifrit_summon_platform_rise_step(void)
{
    PartScene9348 *work = g_scene_work;
    float rise = float_table_sample_smooth(work->phase, g_platform_rise_y_offsets, 5, 1);
    float side3Y;
    float side5Y;

    side3Y = work->yunaStart[1];
    side3Y += 65.0f;
    side3Y += rise;
    work->parts.objects[3].trans.v.y = side3Y;

    side5Y = work->yunaStart[1];
    side5Y += 65.0f;
    side5Y += rise;
    work->parts.objects[5].trans.v.y = side5Y;

    work->yunaTranslation[1] = work->yunaPosition[1] = work->yunaStart[1] + rise;
    work->ifritPosition[1] = work->yunaStart[1] + 47.0f + rise;
    work->phase += 0.1f;
}
