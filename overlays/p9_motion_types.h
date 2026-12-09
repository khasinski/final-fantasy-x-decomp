#ifndef FFX_P9_MOTION_TYPES_H
#define FFX_P9_MOTION_TYPES_H

#include "common.h"

typedef struct P9Vec {
    float x, y, z, w;
} __attribute__((aligned(16))) P9Vec;

/* Keyframe stream: header, then 8-byte entries from +0x10. */
typedef struct P9MotKey {
    s16 ofs;    /* primitive offset from the stream start */
    s16 dur;    /* frame duration (x0x200 per tick) */
    s8 flags;   /* 0x80: loop at the end */
    u8 pad[3];
} P9MotKey;

typedef struct P9MotData {
    u8 pad0[6];
    s16 count;
    u8 pad8[8];
    P9MotKey key[0];
} P9MotData;

/* Animated primitive header (shared by both F11 object kinds). */
typedef struct P9MotHead {
    P9MotData *data;
    int active;
    s16 frame;
    s16 timer;
    u8 pad[4];
} P9MotHead;

#endif
