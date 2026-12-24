#include "particle_part_scene.h"


extern u8 g_platform_rise_y_offsets[];
extern PartScene9612 *g_scene_work;
extern float float_table_sample_smooth(void *, int, int, float);

void dark_ifrit_summon_platform_rise_step(void)
{
    PartScene9612 *s = g_scene_work;
    float d = float_table_sample_smooth(g_platform_rise_y_offsets, 5, 1, s->phase);
    float firstY, secondY, ifritY;

    firstY = s->origin[1];
    firstY += 65.0f;
    firstY += d;
    s->parts.objects[3].trans.v.y = firstY;

    secondY = s->origin[1];
    secondY += 65.0f;
    secondY += d;
    s->parts.objects[5].trans.v.y = secondY;

    ifritY = s->origin[1];
    ifritY += 47.0f;
    ifritY += d;
    s->position[1] = ifritY;

    s->phase += 0.1f;
}
