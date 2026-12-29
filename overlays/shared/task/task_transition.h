#ifndef FFX_TASK_TRANSITION_H
#define FFX_TASK_TRANSITION_H

#include "shared/battle/effect_types.h"

/* The top callback consumes the countdown stored on its owning task. */
static inline void SetTaskCountdown(P8Task *task, int frames, P8TaskFn callback)
{
    task->arg.value = frames;
    task->top->fn = callback;
}

#endif
