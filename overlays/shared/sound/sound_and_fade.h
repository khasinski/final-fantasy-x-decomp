#ifndef FFX_P8_EFFECTS_H
#define FFX_P8_EFFECTS_H

#include "shared/battle/effect_types.h"

typedef struct {
    int type;
    int value;           /* sound index; frames for a wait */
    s16 pan;
    s16 volumeScale;
} P8SeqCmd;

typedef struct {
    float position[4];
    P8List list;
    void *resource;
    P8SeqCmd *commands;
    int pc;
    int wait;
    u16 flags;
} P8SoundSequence;

/* Mode 1 tracks a target, mode 2 uses a shared position. */
typedef struct {
    float offset[4];
    P8SoundSequence sound;
    u8 pad44[0x0C];
    int mode;
    int target;
    u16 flags;
} P8SoundFollower;

/* Effect arrays reserve 0x40 bytes per interpolation. */
typedef struct {
    float start[4];
    float end[4];
    u8 backgroundStart[4];
    u8 backgroundEnd[4];
    int delay;
    int remaining;
    int duration;
    int changeBackground;
    u8 pad38[8];
} P8Fade;

#endif
