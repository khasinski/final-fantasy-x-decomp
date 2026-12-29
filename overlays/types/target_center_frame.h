#ifndef OVERLAYS_TYPES_CENTERFRAME_H
#define OVERLAYS_TYPES_CENTERFRAME_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct CenterFrame {
    float pos[4];
    float sum[4];
    float origin[4];
} CenterFrame;

#endif
