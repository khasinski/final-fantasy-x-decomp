#ifndef FFX_EFFECT_MOTION_TYPES_H
#define FFX_EFFECT_MOTION_TYPES_H

#include "ffx/shape_animation.h"

typedef struct EffectVec {
    float x, y, z, w;
} __attribute__((aligned(16))) EffectVec;

typedef union {
    u32 packed;
    u8 rgba[4];
} ShapeColor;

/* Called only during a fade, with duration > 0. Keep integer rounding. */
static inline u8 ShapeChannel(const ShapeColor *start, const ShapeColor *end,
                              int channel, int frame, int duration)
{
    return (end->rgba[channel] * frame + start->rgba[channel] * (duration - frame)) / duration;
}

/* The player ends at 0x0C. Trails align the next vector to 0x10,
 * while particles store baseScale immediately after the timer. */
typedef struct {
    ShapeAnimation *data;
    s32 playing;
    s16 frame;
    s16 timer;  /* 0x200 ticks per update */
} ShapePlayer;

/* AnimatedTrail and SeededTrail both start with one padded player.
 * EE GCC needs the index scaled before adding the base and header size. */
static inline EffectVec *ShapeTrailSample(void *trail, int index)
{
    return (EffectVec *)(index * sizeof(EffectVec) + (__SIZE_TYPE__)trail + sizeof(EffectVec));
}

/* The initial index is -1 until the first tick advances to frame zero. */
static inline ShapeFrame *ShapePlayerFrame(ShapeAnimation *data, int index)
{
    return (ShapeFrame *)((u8 *)data + ((int)sizeof(*data) + index * (int)sizeof(ShapeFrame)));
}

/* Advance once per draw. Non-looping players hold the last frame. */
static inline ShapeFrame *ShapePlayerTick(ShapePlayer *player)
{
    ShapeAnimation *data = player->data;
    ShapeFrame *frame = ShapePlayerFrame(data, player->frame);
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
        frame = ShapePlayerFrame(data, player->frame);
        player->timer = frame->duration;
    }
    return frame;
}

#endif
