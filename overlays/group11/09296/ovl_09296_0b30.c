/* 09296 callback helper (40 B). */

extern void effect_target_set_transparent(int, int, float);
extern void effect_target_bindeff_off(int);

void fade_death_dissolve_cb(void)
{
    effect_target_set_transparent(-1, 40, 0.0f);
    effect_target_bindeff_off(-1);
}
