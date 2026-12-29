#include "shared/target/target_list_scene.h"

extern u8 g_saved_color_scale[], g_saved_color_offset[];
void Ch_SetMotionSpeed(struct Chr *, int);
void MsEffectEndMotion(int, int);
void yiGetColorScale(void *);
void yiGetColorOffsetInt(void *);
void yiSetColorScale(void *);
void yiSetColorOffset(void *);

void effect_motion_seq_set_speed_battle(MotionSequence *t, int speed)
{
    Ch_SetMotionSpeed(effect_chr_get_handle(t->chr), speed);
}

void effect_motion_seq_end_battle(MotionSequence *t, int mode)
{
    MsEffectEndMotion(t->chr, mode);
    t->finished = 1;
}

void effect_save_screen_color_no_bg(void)
{
    yiGetColorScale(g_saved_color_scale);
    yiGetColorOffsetInt(g_saved_color_offset);
}

void effect_restore_screen_color_no_bg(void)
{
    yiSetColorScale(g_saved_color_scale);
    yiSetColorOffset(g_saved_color_offset);
}
