#ifndef FFX_SCREEN_SPRITE_PACKET_H
#define FFX_SCREEN_SPRITE_PACKET_H

#include "ffx/types.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"

/* A sprite of one color over the whole screen. */
typedef struct {
    u64 dmaTag[2];
    u64 giftag[2];
    GsAdPacket alpha, rgbaq;
    struct {
        s32 x, y, z, unused;
    } corners[2];
} ScreenSpritePacket;

#endif
