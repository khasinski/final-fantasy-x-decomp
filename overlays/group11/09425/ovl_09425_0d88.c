/* 09425 callback wrapper (68 B). */

extern void effect_target_set_transparent(int, int, float);
extern void effect_target_bindeff_off(int);

void dual_fade_death_dissolve_cb(void)
{
    effect_target_set_transparent(-1, 45, 0.0f);
    effect_target_set_transparent(0, 45, 0.0f);
    effect_target_bindeff_off(-1);
}
