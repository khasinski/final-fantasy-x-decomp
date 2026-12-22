/* Shared 09147-family task teardown helper (60 B). */

extern void effect_restore_screen_color(void *);
extern void effect_set_map_color_mod(int);
extern void effect_clear_blur_and_offset(void);
extern int fn_ovl_0af0(void *);

int effect_teardown_screen_state(void *a)
{
    effect_restore_screen_color(a);
    effect_set_map_color_mod(0);
    effect_clear_blur_and_offset();
    return fn_ovl_0af0(a);
}
