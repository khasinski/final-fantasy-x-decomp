/* Shared P6 -O0 helper: light fade cleanup (hash 56790d, 172B). */
#include "p6_overlay.h"
#include "model_light_fade.h"

#include "ovl_resident.h"
typedef struct {
    ModelLight *obj;
} EgoFadeArg;

extern void func_01B08500(void *);
extern void yiSetFogColor(int *);

void EgoBgVal_restore(register EgoFadeArg *arg)
{
    float one[4] __attribute__((aligned(16)));
    int amb[4] __attribute__((aligned(16)));

    func_01B08500(arg->obj);
    __asm__ volatile (
        "vaddw.xyz $vf31, $vf0, $vf0\n\t"
        "vmove.w $vf31, $vf0\n\t"
        "sqc2 $vf31, 0x0(%0)\n\t"
        "lqc2 $vf31, 0x0(%2)\n\t"
        "vftoi0.xyzw $vf31, $vf31\n\t"
        "sqc2 $vf31, 0x0(%1)\n\t"
        :
        : "r"(one), "r"(amb), "r"(arg->obj->originalAmbient)
        : "memory"
    );
    yiSetBackColor(arg->obj->originalColor);
    yiSetColorScale(one);
    yiRenderDisable(4);
    yiRenderEnable(1);
    yiSetFogColor(amb);
}
