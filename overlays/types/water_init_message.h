#ifndef OVERLAYS_TYPES_MSG2C88_H
#define OVERLAYS_TYPES_MSG2C88_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *a;
    void *b;
    int c;
    u8 d;
    u8 pad[3];
} Msg2c88;

#endif
