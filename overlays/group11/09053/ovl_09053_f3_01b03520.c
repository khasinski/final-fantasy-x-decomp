#include "p8_motion.h"
#include "p7_overlay.h"

/* F3 TU rank 53 without its last function (func_01B03600, a 16-byte copy through lq/sq a3,
 * see ovl_09053_01b03600.c). */

extern u_long128 D_01B05EE0;
extern u_long128 D_01B05EF0;
extern u_long128 D_01B05F00;

void effect_motion_seq_set_speed(P8Motion *m, int speed)
{
    effect_target_set_motion_speed(m->id, speed);
}

void effect_motion_seq_end(P8Motion *m, int motion)
{
    if (m->kind == 0) {
        MsEffectEndMotion(m->slot, motion);
    }
    m->done = 1;
}

void effect_clear_blur_and_offset(void)
{
    Sg_Blur(0);
    MsScreenOffset(0.0f, 0.0f);
}

void effect_save_screen_color(void)
{
    yiGetColorScale(&D_01B05EE0);
    yiGetColorOffsetInt(&D_01B05EF0);
    yiGetBackColor(&D_01B05F00);
}

void effect_restore_screen_color(void)
{
    yiSetColorScale(&D_01B05EE0);
    yiSetColorOffset(&D_01B05EF0);
    yiSetBackColor(&D_01B05F00);
}
