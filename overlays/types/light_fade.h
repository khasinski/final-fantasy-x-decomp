#ifndef OVERLAYS_TYPES_FADE_H
#define OVERLAYS_TYPES_FADE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad[0x20];
    float currentColor[4], targetColor[4];
    u8 gap[0x20];
    float targetAmbient[4];
} Fade;

#endif
