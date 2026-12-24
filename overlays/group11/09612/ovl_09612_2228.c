#include "particle_part_scene.h"

extern u8 g_platform_rise_y_offsets[];
extern PartScene9612 *g_scene_work;
extern float float_table_sample_smooth(float, void *, int, int);

/* Lifts the two sides of the platform (objects 3 and 5) and Ifrit himself along the height table. */
void dark_ifrit_summon_platform_rise_step(void)
{
    PartScene9612 *work = g_scene_work;
    float rise = float_table_sample_smooth(work->phase, g_platform_rise_y_offsets, 5, 1);
    float sideHeight3;
    /* DEBT(REG): Reuse step for the offset and phase increment. */
    register float step __asm__("$f2");
    float centerOffset;
    float sideHeight5;
    float centerHeight;
    float phase;

    sideHeight3 = work->origin[1];
    step = 65.0f;
    centerOffset = 47.0f;
    sideHeight5 = sideHeight3;
    centerHeight = sideHeight3;
    __asm__("" : "+f"(sideHeight3), "+f"(centerHeight) :  : "$f1");
    /* DEBT(ORDER): Preserve the center height before shifting the first side. */
    sideHeight5 += step;
    sideHeight3 += step;
    phase = work->phase;
    centerHeight += centerOffset;
    step = 0.1f;
    /* DEBT(ORDER): Load the phase increment before adding the second displacement. */
    __asm__("" :  : "f"(step) : "$f2");
    sideHeight5 += rise;
    centerHeight += rise;
    sideHeight3 += rise;
    phase += step;
    /* DEBT(ORDER): Finish the displacements before storing the results. */
    __asm__("" : "+f"(centerHeight), "+f"(sideHeight3) : "f"(sideHeight5));
    work->parts.objects[5].trans.v.y = sideHeight5;
    /* DEBT(ORDER): volatile keeps this store behind the one before it. */
    *(volatile float *)&work->parts.objects[3].trans.v.y = sideHeight3;
    work->phase = phase;
    /* DEBT(ORDER): volatile keeps this store last. */
    *(volatile float *)&work->position[1] = centerHeight;
}
