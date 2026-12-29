#ifndef FFX_OP_PAD_H
#define FFX_OP_PAD_H

/* Controller state of the effect debug mode, one element for each pad, written by op_pad_set. */
typedef struct OpPadState {
    int now;
    int last;
    int pressed; /* went down since the last call */
    int repeat;  /* pressed, or again and again while held */
    int timer;   /* calls until the next repeat */
} OpPadState;

/* The words of OpPadState, for code that reads it as an array */
enum { OP_PAD_HELD = 0, OP_PAD_PRESSED = 2, OP_PAD_REPEATED = 3 };

/* Third argument of TkGetControlerAnalogHist, see sg_player.c. */
enum { OP_PAD_RIGHT_X = 0, OP_PAD_RIGHT_Y = 1, OP_PAD_LEFT_X = 2, OP_PAD_LEFT_Y = 3 };
enum { MENU_STICK_LOW = 0x18, MENU_STICK_HIGH = 0xE9 };

/* Pad_ReadCurrDevice puts the first button byte (Select, L3, R3, Start and D-pad) in bits 8..15. */
enum {
    OP_PAD_L2 = 0x1, OP_PAD_R2 = 0x2, OP_PAD_L1 = 0x4, OP_PAD_R1 = 0x8,
    OP_PAD_TRIANGLE = 0x10, OP_PAD_CIRCLE = 0x20, OP_PAD_CROSS = 0x40, OP_PAD_SQUARE = 0x80,
    OP_PAD_SELECT = 0x100, OP_PAD_L3 = 0x200, OP_PAD_R3 = 0x400, OP_PAD_START = 0x800,
    OP_PAD_UP = 0x1000, OP_PAD_RIGHT = 0x2000, OP_PAD_DOWN = 0x4000, OP_PAD_LEFT = 0x8000,
    OP_PAD_DIRECTIONS = 0xF000
};

#endif
