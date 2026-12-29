#ifndef OVERLAYS_TYPES_TTTASK_H
#define OVERLAYS_TYPES_TTTASK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct TtTask {
    u8 pad[0x110];
} TtTask;

#endif
