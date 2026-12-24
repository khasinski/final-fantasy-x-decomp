#ifndef OVERLAYS_TYPES_OVLDRAW70_H
#define OVERLAYS_TYPES_OVLDRAW70_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    int flags;
    void *workBuffer;
    u8 blendAlpha;
    u8 blendFix;
    u8 pad0A[6];
    int uOffset;
    int vOffset;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 specularRed;
    u8 specularGreen;
    u8 specularBlue;
    u8 specularAlpha;
    u8 pad20[4];
    void *lightColors;
    void *lightPositions;
    u8 pad2C[0x20];
    u8 baseLevel;
    u8 lightLevel;
    u8 pad4E[0x22];
} OvlDraw70;

#endif
