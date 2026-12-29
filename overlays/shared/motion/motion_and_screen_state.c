#include "motion_sequence.h"
#include "shared/target/effect_targets.h"

/* F3 TU rank 53 without its last function (func_01B03600, a 16-byte copy through lq/sq a3,
 * see saved_background_color.c). */

extern u_long128 g_saved_color_scale;
extern u_long128 g_saved_color_offset;
extern u_long128 g_saved_back_color;

void effect_motion_seq_set_speed(P8Motion *sequence, int speed)
{
    effect_target_set_motion_speed(sequence->id, speed);
}

void effect_motion_seq_end(P8Motion *sequence, int motion)
{
    if (sequence->kind == 0) {
        MsEffectEndMotion(sequence->slot, motion);
    }
    sequence->done = 1;
}

void effect_clear_blur_and_offset(void)
{
    Sg_Blur(0);
    MsScreenOffset(0.0f, 0.0f);
}

void effect_save_screen_color(void)
{
    yiGetColorScale(&g_saved_color_scale);
    yiGetColorOffsetInt(&g_saved_color_offset);
    yiGetBackColor(&g_saved_back_color);
}

void effect_restore_screen_color(void)
{
    yiSetColorScale(&g_saved_color_scale);
    yiSetColorOffset(&g_saved_color_offset);
    yiSetBackColor(&g_saved_back_color);
}
