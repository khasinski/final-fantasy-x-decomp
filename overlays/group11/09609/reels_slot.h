#ifndef FFX_09609_REELS_SLOT_H
#define FFX_09609_REELS_SLOT_H

#include "common.h"

/* Slot machine of Wakka's overdrive. The field names are guessed from their use. */
typedef struct {
    s32 count;
    u8 *symbols;
} ReelStrip;

typedef struct {
    ReelStrip *strip;       /* 0x00 */
    s32 pos;                /* 0x04: symbol in units of 1/65536 */
    s32 speed;              /* 0x08 */
    s32 timer;              /* 0x0C */
    s32 target;             /* 0x10: position at which it stops */
    s32 blink;              /* 0x14: -3 to 3, brightness of symbol 10 */
    s32 state;              /* 0x18: 0 stands, 1 gets faster, 2 turns, 3 stops at the next symbol, 4 bounces */
} Reel;

/* The three reels of one try */
typedef struct {
    Reel reels[3];          /* 0x00 */
    s32 speed;              /* 0x54: when it turns */
    s32 x, y;               /* 0x58 */
    s32 timer;              /* 0x60 */
    s32 stopped;            /* 0x64: reels that the player has stopped */
    s32 state;              /* 0x68 */
    s32 resultFrames;       /* 0x6C: left until the small result strip is fully visible */
    s32 matched;            /* 0x70: all symbols are the same */
    s32 visible;            /* 0x74 */
    float timeLeft;         /* 0x78: of the limit timer */
} ReelGroup;

typedef struct {
    ReelGroup groups[4];    /* 0x000 */
    s32 reelSet[4];         /* 0x1F0: which strips a group uses */
    s32 cur_idx;            /* 0x200 */
    s32 count;              /* 0x204 */
    s32 state;              /* 0x208 */
} SlotMgr;

#if defined(__R5900__)
typedef char SlotMgrLayout[
    sizeof(Reel) == 0x1C && sizeof(ReelGroup) == 0x7C && offsetof(SlotMgr, reelSet) == 0x1F0 &&
    offsetof(SlotMgr, state) == 0x208 ? 1 : -1];
#endif

#endif
