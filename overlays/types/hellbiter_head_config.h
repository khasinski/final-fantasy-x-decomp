#ifndef OVERLAYS_TYPES_CFG09393_H
#define OVERLAYS_TYPES_CFG09393_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Cfg09393 {
    int unk00;
    int count;
    u8 pad08[0x0C];
    u8 ids[0xB0];
    void *chrs[3];
} Cfg09393;

#endif
