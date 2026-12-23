#include "particle_part_scene.h"


extern PartScene9348 *g_scene_work;
extern u8 g_platform_rise_y_offsets[];
extern float float_table_sample_smooth(void *, int, int, float);

void ifrit_summon_platform_rise_step(void) {
    PartScene9348 *s = g_scene_work;
    float f = float_table_sample_smooth(g_platform_rise_y_offsets, 5, 1, s->phase);
    float first;
    float phase;
    /* DEBT(REG): Use f3 for the center height. */
    register float base __asm__("$f3");
    float second;
    /* DEBT(REG): Reuse f5 for the height and phase increments. */
    register float step __asm__("$f5");
    float offset;
    float height;

    base = s->vec1570[1];
    step = 65.0f;
    first = base;
    offset = 47.0f;
    /* DEBT(ORDER): Materialize the center offset after the first height copy. */
    __asm__("" :  :  : "$f2", "$f4");
    height = base + f;
    second = first;
    /* DEBT(ORDER): Copy the second height after computing the shared one. */
    __asm__ volatile("" : "+f"(second), "+f"(first) : "f"(height) : "$f2", "memory");
    first = first + step;
    phase = s->phase;
    second = second + step;
    base = base + offset;
    step = 0.1f;
    first = first + f;
    /* DEBT(ORDER): Load the phase increment before adjusting the first height. */
    /* DEBT(ORDER): Finish the first adjustment before storing the shared height. */
    __asm__("" : "+f"(first) : "f"(phase), "f"(base), "f"(step) : "memory");
    s->vec14E0[1] = height;
    phase = phase + step;
    s->vec1540[1] = height;
    /* DEBT(ORDER): Finish the second height store before adjusting the center. */
    __asm__("" : "+f"(phase), "+f"(height), "+f"(base) : "m"(s->vec14E0[1]), "m"(s->vec1540[1]) : "$f6");
    base = base + f;
    /* DEBT(ORDER): Adjust the center before the second side. */
    __asm__("" : "+f"(second) : "f"(base));
    second = second + f;
    /* DEBT(ORDER): Finish both side heights before writing positions. */
    __asm__("" : "+f"(first) : "f"(second));
    *(volatile float *)&s->parts.objects[3].trans.v.y = first;
    *(volatile float *)&s->phase = phase;
    *(volatile float *)&s->vec1560[1] = base;
    *(volatile float *)&s->parts.objects[5].trans.v.y = second;
}
