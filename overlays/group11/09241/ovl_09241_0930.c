/* 09241 tail-call helper (12 B). */

extern void effect_target_set_visible(int, int);

void reappear_show_caster_cb(void)
{
    effect_target_set_visible(-1, 1);
}
