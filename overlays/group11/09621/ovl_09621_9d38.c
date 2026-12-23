#include "ego_screen_shake.h"

extern ScreenShake D_01B00C10;
extern EgoChr D_01B015B0;               /* the caster */

extern void ChN_DataDispose(s32, s32);
extern void ChN_DisposeSystemMGRP(s32, s32);
extern void effect_clear_screen_offset(void *);

static __inline__ void screen_shake_free(ScreenShake *shake)
{
    ScreenShake *m = shake;
    effect_clear_screen_offset(&m);
}

s32 jecht_shot_cleanup(void)
{
    ego_chr_detach(&D_01B015B0);
    ego_chr_restore(&D_01B015B0);
    ego_node_detach(&D_01B00C10.node);
    screen_shake_free(&D_01B00C10);
    ChN_DataDispose(0x301E, 0);
    ChN_DisposeSystemMGRP(0x301E, 1);
    return 0;
}
