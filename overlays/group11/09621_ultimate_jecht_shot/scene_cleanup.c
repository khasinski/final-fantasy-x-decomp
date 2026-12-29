#include "shared/ego/camera/screen_shake.h"

extern ScreenShake g_screen_shake;
extern EgoChr g_caster_ego_chr;               /* the caster */

extern int ChN_DataDispose(s32, s32);
extern void ChN_DisposeSystemMGRP(s32, s32);
extern void effect_clear_screen_offset(void *);

static __inline__ void screen_shake_free(ScreenShake *shake)
{
    ScreenShake *m = shake;
    effect_clear_screen_offset(&m);
}

s32 jecht_shot_cleanup(void)
{
    ego_chr_detach(&g_caster_ego_chr);
    ego_chr_restore(&g_caster_ego_chr);
    ego_node_detach(&g_screen_shake.node);
    screen_shake_free(&g_screen_shake);
    ChN_DataDispose(0x301E, 0);
    ChN_DisposeSystemMGRP(0x301E, 1);
    return 0;
}
