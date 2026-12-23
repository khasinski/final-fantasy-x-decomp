#include "vu0.h"
#include "vu0_overlay.h"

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

extern void EgoNode_visit(ColorCommand *);
extern void yiSetColorOffset(int *);

/* Interpolate the current color toward the target and pack all four lanes. */
#define SMOOTH_COLOR(current, target, step, packed) \
    OVL_APPROACH_FTOI0(current, target, step, packed)

/* Copy the final color and produce its packed integer counterpart. */
#define FINISH_COLOR(current, target, packed) \
    OVL_COPY_FTOI0(current, target, packed)

/* Advance the color and the interpolation fraction by one step. */
#define ADVANCE_COLOR(current, delta, step, packed) \
    OVL_STEP_FTOI0(current, delta, step, packed)

void EgoBgAmb_visit(ColorCommand *command)
{
    int packed[4] __attribute__((aligned(16)));
    ColorEffect_09197 *effect;
    EgoNode_visit(command);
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
