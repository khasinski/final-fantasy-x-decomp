#ifndef OVERLAYS_TYPES_CMD3_H
#define OVERLAYS_TYPES_CMD3_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s16 op;
    s16 a;
    int b;
    int c;
} Cmd3;

#endif
