#include "common.h"

extern void *g_caster_hsv_palette;
extern s32 g_hsv_fade_frames_left;

extern void *effect_target_get_handle(s32);
extern void op_chara_hsv(void *, void *, s32, s32, s32, s32);
extern void effect_task_free(void *);

void sin_death_hsv_fade_task(void *arg0)
{
    s32 rem;
    s32 t;
    s32 a2;
    s32 a3;
    s32 t0;
    s32 d = 120;

    rem = --g_hsv_fade_frames_left;
    t = d - rem;
    a2 = (t * 768) / d;
    a3 = (t * -96) / 120;
    t0 = (t * -52) / 120;
    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, a2, a3, t0, 0);
    if (g_hsv_fade_frames_left <= 0) {
        effect_task_free(arg0);
    }
}
