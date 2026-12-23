#include "vu0.h"
#include "vu0_overlay.h"

typedef struct {
    u8 pad00[0x20];
    float start[4];
    float end[4];
    float delta[4];
    float start2[4];
    float end2[4];
    float delta2[4];
    u8 pad80[0x50];
    float duration;
    int tick;
    u8 padD8[0x10];
    unsigned flags;
} VectorTransition;

typedef struct {
    VectorTransition *transition;
    int enabled;
    float duration;
} TransitionCommand;

void EgoBgValL_start_fade(TransitionCommand *command)
{
    VectorTransition *transition = command->transition;
    int enabled = command->enabled;
    transition->duration = command->duration;
    transition->tick = 0;
    if (enabled) {
        transition->flags |= 1;
    } else {
        float *nextStart = transition->start2;
        float *delta = transition->delta;
        float *end = transition->end;
        float *start = transition->start;
        float *nextDelta = transition->delta2;
        float *nextEnd = transition->end2;
        transition->flags &= ~1U;
        OVL_SUB_XYZW_2_NR(delta, end, start, nextDelta, nextEnd, nextStart);
    }
}
