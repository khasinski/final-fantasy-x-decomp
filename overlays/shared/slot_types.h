#ifndef OVL_09609_REELS_SLOT_H
#define OVL_09609_REELS_SLOT_H

#include "common.h"

/* The slot machine of Wakka's overdrives. One group of three reels runs after the other, up to four groups. */

/* A reel on the screen, in points */
#define REEL_WIDTH 55
#define REEL_HEIGHT 105
#define REEL_SYMBOL_HEIGHT 35

/* Symbols on a reel, from top to bottom. */
typedef struct {
    s32 count;
    u8 *symbols;
} ReelStrip;

typedef struct {
    ReelStrip *strip;
    s32 pos;                    /* 0x04; 16.16, the integer part is the symbol at the top */
    s32 speed;                  /* 0x08 */
    s32 timer;                  /* 0x0C; frames left of the start or of the bounce after the stop */
    s32 target;                 /* 0x10; position where the reel stops */
    s32 pulse_phase;            /* 0x14; counts from -3 to 3, brightness of symbol 10 */
    s32 state;                  /* 0x18; 0: stands still, 1: starts, 2: turns, 3: stops at the next symbol, 4: bounces */
} Reel;

typedef struct {
    Reel reels[3];
    s32 spin_speed;             /* 0x54 */
    s32 reels_x, reels_y;       /* 0x58; of the first reel on the screen */
    s32 timer;                  /* 0x60; frames left in the state */
    s32 cur_reel;               /* 0x64; reel that the button stops next */
    s32 state;                  /* 0x68; 0: moves in, 1: turns, 2: shows the result, 3: moves out, 4: finished */
    s32 strip_fade_timer;       /* 0x6C; frames until the small strip with the result is opaque */
    s32 is_match;               /* 0x70; 1: three equal symbols */
    s32 visible;                /* 0x74 */
#ifndef FFX_EFFECT_EARLY_REELS
    float time_left;            /* 0x78; time left when the last reel stopped, of 20 */
#endif
} ReelGroup;

typedef struct {
    ReelGroup groups[4];
    s32 reel_sets[4];           /* 0x1F0; strips that each group uses, also the row of its result */
    s32 cur_idx;                /* 0x200 */
    s32 count;                  /* 0x204; groups in this turn */
    s32 state;                  /* 0x208; 0: prepare the group, 1: run it, 2: finished */
} ReelsSlot;

#endif
