#ifndef FFX_P8_CHARACTER_PATH_H
#define FFX_P8_CHARACTER_PATH_H

#include "shared/motion/motion_sequence.h"

typedef __typeof__(((P8Vec *)0)->v) P8Point;
typedef struct P8CharacterPath P8CharacterPath;

enum {
    P8_PATH_RUN_SEQUENCE_DURING_DELAY = 1,
    P8_PATH_COMPLETE = 0x8000
};

/* Control points are offsets from the starting position. The final
 * frame uses the absolute destination and fires onArrival once. */
struct P8CharacterPath {
    P8Motion motion;
    P8Point origin, destination;
    P8Point control[5];
    void (*onStep)(P8CharacterPath *);
    void (*onArrival)(P8CharacterPath *);
    float progress, increment;
    int characterId;
    s32 remaining, delay;
    u8 padAC[4];
    u16 flags;
    u8 padB2[0xE];
};

#endif
