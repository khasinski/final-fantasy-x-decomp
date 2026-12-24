#ifndef OVL_09734_SYS_MOTION_SEQ_H
#define OVL_09734_SYS_MOTION_SEQ_H

#include "common.h"

/* One system motion of a sequence; motion 0 ends the list. The callback runs in every frame of the motion. */
typedef struct SysMotionEntry {
    int motion;
    int endFrame;               /* 0x04; 0: the whole motion */
    void (*callback)(int);
    int callbackArg;
} SysMotionEntry;

struct Chr;

typedef struct SysMotionSeq {
    SysMotionEntry *entries;
    struct Chr *chr;
    int index;
    int seqFrame;               /* 0x0C; Ch_GetSeqFrame of the running motion, 0: not started */
} SysMotionSeq;

#endif
