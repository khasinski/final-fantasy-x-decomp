#include "scene.h"

extern u8 D_01B02DC0[], D_01B02DD0[];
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
    yiGetColorScale(D_01B02DC0);
    yiGetColorOffsetInt(D_01B02DD0);
}

void effect_restore_screen_color_no_bg(void)
{
    yiSetColorScale(D_01B02DC0);
    yiSetColorOffset(D_01B02DD0);
}
