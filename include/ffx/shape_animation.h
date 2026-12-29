#ifndef FFX_SHAPE_ANIMATION_H
#define FFX_SHAPE_ANIMATION_H

#include "common.h"

enum { SHAPE_FRAME_LOOP = 0x80 }; /* on the last frame of an OP animation */

/* Shape animation and texture relocation share the same eight-byte entries.
   ATEL wraps at frameCount. Effects and texture relocation use packetCount. */
typedef struct ShapeFrame {
    s16 offset;
    s16 duration;
    s8 flags;
    u8 pad05[3];
} ShapeFrame;

typedef struct ShapeAnimation {
    u8 pad00[4];
    s16 frameCount;
    s16 packetCount;
    u8 pad08[8];
    ShapeFrame frames[0];
} ShapeAnimation;

/* Sprite emitters share the animation data but time each particle separately. */
typedef struct {
    u16 frame, timer;
} SpriteFrameCursor;

#endif
