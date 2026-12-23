#include "common.h"
#include "ffx/chr_shade.h"
#include "ovl_resident.h"

extern void *D_01B00788;
extern float D_01B00974;
extern s32 D_01B00F6C;
extern float D_01B01000;
extern s32 D_01B01004;
extern s32 D_01B011EC;
extern s32 D_01B011F8;

extern void effect_chr_build_mdc_delhide(void);
extern void func_01B01410(float);

int func_01B01948(void)
{
    effect_chr_build_mdc_delhide();
    D_01B01000 = 1.0f;
    return 1;
}

int func_01B01978(void)
{
    if (D_01B011EC >= 61 || (D_01B00F6C != 0 && D_01B011F8 >= 186)) {
        if (Sg_GetCurExecFrames()) {
            D_01B01000 -= 1.0f / D_01B00974;
        }
        D_01B01000 = (D_01B01000 < 0.0f) ? 0.0f : ((D_01B01000 > 1.0f) ? 1.0f : D_01B01000);
        {
            void *p = D_01B00788;
            float v = D_01B01000;
            __asm__("" :  :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            Ch_SetTransparent(p, v, 0);
        }
        func_01B01410(D_01B01000);
        if (D_01B01000 == 0.0f) {
            D_01B01004 = 1;
            return 0;
        }
    }
    return 1;
}
