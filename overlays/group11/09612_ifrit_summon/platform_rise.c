#include "group11/09348_ifrit_summon/particle_part_scene.h"

extern u8 g_platform_rise_y_offsets[];
extern PartScene9612 *g_scene_work;
extern float float_table_sample_smooth(float, void *, int, int);

/* Lifts the two sides of the platform (objects 3 and 5) and Ifrit himself along the height table. */
void dark_ifrit_summon_platform_rise_step(void)
{
    PartScene9612 *work = g_scene_work;
    float rise = float_table_sample_smooth(work->phase, g_platform_rise_y_offsets, 5, 1);
    float side3Y;
    float side5Y;
    float ifritY;

    side3Y = work->origin[1];
    side3Y += 65.0f;
    side3Y += rise;
    work->parts.objects[3].trans.v.y = side3Y;

    side5Y = work->origin[1];
    side5Y += 65.0f;
    side5Y += rise;
    work->parts.objects[5].trans.v.y = side5Y;

    ifritY = work->origin[1];
    ifritY += 47.0f;
    ifritY += rise;
    work->position[1] = ifritY;

    work->phase += 0.1f;
}
