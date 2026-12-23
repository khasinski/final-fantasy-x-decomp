#include "scene.h"
#include "ovl_resident.h"

extern Scene9642 *D_01B09148;

extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

void shiva_summon_short_fade_blur_in(void)
{
    u8 *p = (u8 *)D_01B09148;
    BlurTrack *blur;

    effect_screen_fade_gray_start((P8Fade *)(p + 0xB80), 1, 0, 1.0f, 0.5f);
    ClearBlurCallback(&((Scene9642 *)p)->blur);
    p += 0xAE0;
    blur = (BlurTrack *)p;
    blur->start = 0x64;
    blur->end = 0;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x96);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}
