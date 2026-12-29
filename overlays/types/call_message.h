#ifndef OVERLAYS_TYPES_CALLMSG_H
#define OVERLAYS_TYPES_CALLMSG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union {
    void *p[6];
    int w[6];
    float f[6];
    u8 b[24];
} CallMsg;

#endif
