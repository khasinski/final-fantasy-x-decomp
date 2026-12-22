#include "scene.h"
#include "ovl_resident.h"

extern Scene9642 *D_01B09148;

extern void func_01B08218(BlurTrack *, int);
extern void func_01B08368(P8Fade *, int, int, float, float);

void func_01B01510(void)
{
    u8 *p = (u8 *)D_01B09148;
    BlurTrack *blur;

    func_01B08368((P8Fade *)(p + 0xB80), 1, 0, 1.0f, 0.5f);
    ClearBlurCallback(&((Scene9642 *)p)->blur);
    p += 0xAE0;
    blur = (BlurTrack *)p;
    blur->start = 0x64;
    blur->end = 0;
    blur->delay = 0;
    func_01B08218(blur, 0x96);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}
