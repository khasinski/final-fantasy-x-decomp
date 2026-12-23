#include "common.h"
#include "ffx/chr_shade.h"
#include "ovl_resident.h"

extern void *D_01B006A8;
extern float D_01B007B0;
extern s32 D_01B009C4;
extern float D_01B00AB0;
extern s32 D_01B00AB4;
extern s32 D_01B00AB8;

extern void doom_draw_glow_model(float);

int doom_fade_update(void)
{
    if (D_01B009C4 != 0 && D_01B00AB8 < 153) {
        return 1;
    }
    if (Sg_GetCurExecFrames()) {
        D_01B00AB0 -= 1.0f / D_01B007B0;
    }
    D_01B00AB0 = (D_01B00AB0 < 0.0f) ? 0.0f : ((D_01B00AB0 > 1.0f) ? 1.0f : D_01B00AB0);
    {
        void *p = D_01B006A8;
        float v = D_01B00AB0;
        __asm__("" :  :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        Ch_SetTransparent(p, v, 0);
    }
    doom_draw_glow_model(D_01B00AB0);
    if (D_01B00AB0 == 0.0f) {
        D_01B00AB4 = 1;
        return 0;
    }
    return 1;
}
