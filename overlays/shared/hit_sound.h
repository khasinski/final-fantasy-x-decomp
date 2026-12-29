#ifndef FFX_P8_HIT_EFFECT_H
#define FFX_P8_HIT_EFFECT_H

#include "sound_and_fade.h"

/* Each scripted hit reserves 0x40 bytes in the overlay heap for its sound. */
typedef struct {
    P8SoundSequence sound;
    u8 pad34[0xC];
} P8HitSound;

#endif
