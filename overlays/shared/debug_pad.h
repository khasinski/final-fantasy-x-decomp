#ifndef OVERLAYS_DEBUG_PAD_H
#define OVERLAYS_DEBUG_PAD_H

#include "ffx/op_pad.h"   /* the button bits */

/* What the pad moves in effect_debug_pad_transform_ctrl. */
enum {
    DEBUG_MOVE_WORLD,
    DEBUG_MOVE_VIEW,
    DEBUG_MOVE_LOCK,
    DEBUG_MOVE_COUNT
};

#endif
