#ifndef FFX_09490_SHAPE_PLAYER_GATED_H
#define FFX_09490_SHAPE_PLAYER_GATED_H

#include "shared/motion/effect_motion_types.h"
#include "shared/battle/resident_api.h"

/* ShapePlayerTick for a scene that can be paused: the player only advances in a frame that executes. */
static inline ShapeFrame *ShapePlayerTickGated(ShapePlayer *player)
{
    ShapeAnimation *data = player->data;
    ShapeFrame *frame = &data->frames[player->frame];

    if (Sg_GetCurExecFrames() == 0 && player->frame <= 0) {
        return &data->frames[0];
    }
    if (Sg_GetCurExecFrames() == 0) {
        return frame;
    }
    if (player->playing && (player->timer -= 0x200) <= 0) {
        if (++player->frame >= data->packetCount) {
            if (frame->flags & 0x80) {
                player->frame = 0;
            } else {
                player->frame--;
                player->playing = 0;
                return frame;
            }
        }
        frame = &data->frames[player->frame];
        player->timer = frame->duration;
    }
    return frame;
}

#endif
