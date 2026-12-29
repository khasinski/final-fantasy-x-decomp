#include "common.h"

extern void *g_caster_hsv_palette;
extern s32 g_hsv_fade_frames_left;

extern void *effect_target_get_handle(s32);
extern void op_chara_hsv(void *, void *, s32, s32, s32, s32);
extern void effect_task_free(void *);

void sin_death_hsv_fade_task(void *task)
{
    s32 rem;
    s32 t;
    s32 hue;
    s32 saturation;
    s32 value;
    s32 d = 120;

    rem = --g_hsv_fade_frames_left;
    t = d - rem;
    hue = (t * 768) / d;
    saturation = (t * -96) / 120;
    value = (t * -52) / 120;
    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, hue, saturation, value, 0);
    if (g_hsv_fade_frames_left <= 0) {
        effect_task_free(task);
    }
}
