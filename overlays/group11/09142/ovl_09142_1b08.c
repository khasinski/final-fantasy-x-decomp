#include "common.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
extern void *D_01B00658;
extern s32 D_01B00AB4;
extern float D_01B00BA0;

extern void death_draw_glow_model(float);

int death_fade_update(void)
{
    if (Sg_GetCurExecFrames()) {
        if (D_01B00AB4 != 0) {
            D_01B00BA0 -= 0.033333336f;
        } else {
            D_01B00BA0 -= 0.04f;
        }
    }
    D_01B00BA0 = (D_01B00BA0 < 0.0f) ? 0.0f : ((D_01B00BA0 > 1.0f) ? 1.0f : D_01B00BA0);
    {
        void *p = D_01B00658;
        float v = D_01B00BA0;
        __asm__("" :  :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        Ch_SetTransparent(p, v, 0);
    }
    Ch_DrawMainSituation(1);
    death_draw_glow_model(D_01B00BA0);
    if (D_01B00BA0 == 0.0f) {
        return 0;
    }
    return 1;
}
