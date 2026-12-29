#ifndef FFX_P8_MOTION_H
#define FFX_P8_MOTION_H

#include "shared/battle/effect_types.h"

typedef struct {
    int cmd, arg;
} P8MotCmd;

/* The interpreter increments pc before fetching a command. A zero wait
 * polls the motion backend selected by kind instead of counting frames. */
typedef struct {
    const P8MotCmd *cmds;
    int id, slot;
    sptr handle;                /* of the character, a number as in P8Targets.handles */
    int pc, done;
    s16 wait;
    u16 timer;
    s16 kind;
} P8Motion;

#endif
