/* 09362 callback wrapper (40 B). */

extern void effect_target_set_transparent(int, int, float);
extern void effect_target_bindeff_off(int);

void quick_fade_death_dissolve_cb(void)
{
    effect_target_set_transparent(-1, 20, 0.0f);
    effect_target_bindeff_off(-1);
}
