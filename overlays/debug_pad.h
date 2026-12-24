#ifndef OVERLAYS_DEBUG_PAD_H
#define OVERLAYS_DEBUG_PAD_H

/* Buttons in the result of TkGetControlerHist: the bits of the PlayStation pad. */
enum {
    PAD_L2 = 1,
    PAD_R2 = 2,
    PAD_L1 = 4,
    PAD_R1 = 8,
    PAD_TRIANGLE = 0x10,
    PAD_CIRCLE = 0x20,
    PAD_CROSS = 0x40,
    PAD_SQUARE = 0x80,
    PAD_UP = 0x1000,
    PAD_RIGHT = 0x2000,
    PAD_DOWN = 0x4000,
    PAD_LEFT = 0x8000
};

/* What the pad moves in effect_debug_pad_transform_ctrl. */
enum {
    DEBUG_MOVE_WORLD,
    DEBUG_MOVE_VIEW,
    DEBUG_MOVE_LOCK,
    DEBUG_MOVE_COUNT
};

#endif
