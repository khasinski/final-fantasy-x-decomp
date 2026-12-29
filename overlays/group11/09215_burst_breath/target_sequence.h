#ifndef OVL_09215_SEQUENCE_H
#define OVL_09215_SEQUENCE_H

#include "shared/motion/motion_sequence.h"

typedef struct {
    P8Motion motion;
    int index, delay, done;
    short phase;
} Sequence;

#endif
