#include "particle_part_scene.h"


extern u8 g_platform_rise_y_offsets[];
extern PartScene9612 *g_scene_work;
extern float float_table_sample_smooth(float, void *, int, int);

void dark_ifrit_summon_platform_rise_step(void)
{
    PartScene9612 *s = g_scene_work;
    float d = float_table_sample_smooth(s->phase, g_platform_rise_y_offsets, 5, 1);
    float f3;
    /* DEBT(REG): Reuse f2 for the offset and phase increment. */
    register float f2 __asm__("$f2");
    float f6;
    /* DEBT(REG): Keep the second object height in f5. */
    float f5;
    float f4;
    float f1;

    f3 = s->origin[1];
    f2 = 65.0f;
    f6 = 47.0f;
    f5 = f3;
    f4 = f3;
    __asm__("" : "+f"(f3), "+f"(f4) :  : "$f1");
    /* DEBT(ORDER): Preserve the center height before shifting the first side. */
    f5 += f2;
    f3 += f2;
    f1 = s->phase;
    f4 += f6;
    f2 = 0.1f;
    /* DEBT(ORDER): Load the phase increment before adding the second displacement. */
    __asm__("" :  : "f"(f2) : "$f2");
    f5 += d;
    f4 += d;
    f3 += d;
    f1 += f2;
    /* DEBT(ORDER): Finish the displacements before storing the results. */
    __asm__("" : "+f"(f4), "+f"(f3) : "f"(f5));
    s->parts.objects[5].trans.v.y = f5;
    /* DEBT(ORDER): volatile keeps this store behind the one before it. */
    *(volatile float *)&s->parts.objects[3].trans.v.y = f3;
    s->phase = f1;
    /* DEBT(ORDER): volatile keeps this store last. */
    *(volatile float *)&s->position[1] = f4;
}
