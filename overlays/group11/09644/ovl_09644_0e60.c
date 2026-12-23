#include "common.h"

extern int func_01B00FC8(int);
extern void effect_clear_blur_and_offset(void);
extern void effect_restore_screen_color(void);
extern void effect_set_map_color_mod(int);

int effect_teardown_screen_state(int a0)
{
    effect_restore_screen_color();
    effect_set_map_color_mod(0);
    effect_clear_blur_and_offset();
    return func_01B00FC8(a0);
}
