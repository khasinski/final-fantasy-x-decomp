#ifndef OVL_09559_SHAPE_DRAW_H
#define OVL_09559_SHAPE_DRAW_H

#include "common.h"

typedef struct {
    u16 pad00, flags;
    u32 color;
    unsigned long flags08;
    void *matrix;
    void *packet;
    u8 flags18;
    u8 pad19[3];
    void *matrix1C;
    u8 pad20[0x10];
} ShapeDraw;

#endif
