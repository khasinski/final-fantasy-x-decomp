#include "vu0.h"

typedef struct {
    void *descriptor;
    u8 pad04[0x1C];
    float startColor[4];
    float endColor[4];
    u8 pad40[0x18];
    int active;
} ColorEffect;

extern u8 D_01B08CF0[];
extern void func_01B0C720(ColorEffect **);
extern void func_00173740(int *);
extern void yiRenderEnable(int);

/* DEBT(REG): the original helper uses $2 to broadcast 128.0f
 * as the intensity to a float color and its packed integer counterpart. */
#define INIT_COLORS(start, end, packed) \
    /* DEBT(FAKE): The handwritten template fixes the encoding or placement of lui. */ \
    __asm__ volatile( \
        "lui $2, 0x4300\n\t" \
        "qmtc2 $2, $vf28\n\t" \
        "vmr32.xyzw $vf28, $vf28\n\t" \
        "vaddw.xyz $vf28, $vf0, $vf28w\n\t" \
        "sqc2 $vf28, 0(%0)\n\t" \
        "sqc2 $vf28, 0(%1)\n\t" \
        "vftoi0.xyzw $vf28, $vf28\n\t" \
        "sqc2 $vf28, 0(%2)" \
        : : "r"(start), "r"(end), "r"(packed) : "$2", "memory")

void func_01B0C320(ColorEffect **command)
{
    ColorEffect *effect;
    int packed[4] __attribute__((aligned(16)));

    (*command)->descriptor = D_01B08CF0;
    effect = *command;
    func_01B0C720(command);
    /* DEBT(FAKE): INIT_COLORS supplies the handwritten lui sequence at this use. */
    INIT_COLORS(effect->startColor, effect->endColor, packed);
    func_00173740(packed);
    yiRenderEnable(4);
    effect->active = 1;
}
