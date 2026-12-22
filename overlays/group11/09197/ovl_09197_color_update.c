#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    float current[4];
    float target[4];
    float delta[4];
    float step;
    float progress;
    int smooth;
} ColorEffect_09197;

typedef struct {
    ColorEffect_09197 *effect;
    u8 flags;
} ColorCommand;

extern void func_01B0C810(ColorCommand *);
extern void yiSetColorOffset(int *);

/* Interpolate the current color toward the target and pack all four lanes. */
#define SMOOTH_COLOR(current, target, step, packed) \
    __asm__ volatile ("lqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\t" \
        "vsub.xyzw $vf30, $vf30, $vf31\n\tvmulx.xyzw $vf30, $vf30, $vf29x\n\t" \
        "vadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%3)" \
        : : "r"(current), "r"(target), "r"(step), "r"(packed) : "memory")

/* Copy the final color and produce its packed integer counterpart. */
#define FINISH_COLOR(current, target, packed) \
    __asm__ volatile ("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%2)" \
        : : "r"(current), "r"(target), "r"(packed) : "memory")

/* Advance the color and the interpolation fraction by one step. */
#define ADVANCE_COLOR(current, delta, step, packed) \
    __asm__ volatile ("lqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf30, 0(%1)\n\tlqc2 $vf29, 0(%2)\n\t" \
        "vmulx.xyzw $vf30, $vf30, $vf29x\n\tvadd.xyzw $vf31, $vf31, $vf30\n\t" \
        "vaddx.y $vf29, $vf29, $vf29x\n\tsqc2 $vf31, 0(%0)\n\tsqc2 $vf29, 0(%2)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%3)" \
        : : "r"(current), "r"(delta), "r"(step), "r"(packed) : "memory")

void func_01B0C458(ColorCommand *command)
{
    int packed[4] __attribute__((aligned(16)));
    ColorEffect_09197 *effect;
    func_01B0C810(command);
    if (!(u8)(command->flags & 1)) return;
    effect = command->effect;
    if (effect->smooth) {
        SMOOTH_COLOR(effect->current, effect->target, &effect->step, packed);
    } else if (effect->progress >= 1.0f) {
        FINISH_COLOR(effect->current, effect->target, packed);
    } else {
        ADVANCE_COLOR(effect->current, effect->delta, &effect->step, packed);
    }
    yiSetColorOffset(packed);
}
