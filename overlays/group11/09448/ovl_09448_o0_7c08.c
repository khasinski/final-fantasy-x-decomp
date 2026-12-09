/* Shared P6 -O0 helper: light fade init (hash dbac5b, 312B). */
#include "p6_overlay.h"
#include "model_light_fade.h"

extern void func_01B082A8(void *);
extern void func_00173520(int *);
extern void func_00173720(float *);
extern void func_00173888(int *);
extern void func_00173A70(int);

void func_01B07C08(register ModelLightInit *arg)
{
    ModelLight *obj = arg->object;
    int amb[4] __attribute__((aligned(16)));

    func_01B082A8(arg);
    func_00173520(obj->originalColor);
    func_00173888(amb);
    __asm__ volatile (
        "lqc2 $vf31, 0x0(%1)\n\t"
        "vitof0.xyzw $vf30, $vf31\n\t"
        "sqc2 $vf30, 0x0(%2)\n\t"
        "vsub.xyzw $vf31, $vf0, $vf0\n\t"
        "sqc2 $vf31, 0x0(%4)\n\t"
        "sqc2 $vf31, 0x0(%7)\n\t"
        "vaddw.xyz $vf31, $vf0, $vf0\n\t"
        "vmove.w $vf31, $vf0\n\t"
        "sqc2 $vf31, 0x0(%0)\n\t"
        "sqc2 $vf31, 0x0(%3)\n\t"
        "sqc2 $vf31, 0x0(%5)\n\t"
        "sqc2 $vf31, 0x0(%6)\n\t"
        :
        : "r"(obj->currentAmbient), "r"(amb), "r"(obj->originalAmbient),
          "r"(obj->factors), "r"(obj->ambientDelta),
          "r"(obj->currentColor), "r"(obj->color), "r"(obj->colorDelta)
        : "memory"
    );
    func_00173720(obj->currentColor);
    func_00173A70(4);
    obj->flags = 1;
    obj->endThreshold = 1.0f;
    obj->darkThreshold = 0.005f;
    obj->progress = 1.0f;
}
