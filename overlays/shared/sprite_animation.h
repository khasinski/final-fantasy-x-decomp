#ifndef FFX_SPRITE_ANIMATION_H
#define FFX_SPRITE_ANIMATION_H

#include "ffx/shape_animation.h"

/* These sprite emitters clear the four packet parameters in one 64-bit store.
 * The trailing quadword is part of the 0x30-byte work area. */
typedef struct {
    u16 field00, flags;
    u32 color;
    unsigned long packedParams;
    void *matrix, *packet;
    u8 field18;
    u8 pad19[3];
    void *secondMatrix;
    u8 pad20[16];
} SpriteDraw;

void *op_shape_draw(void *, SpriteDraw *);

/* Sprites draw the current frame before accumulating 0x100 ticks.
 * Only looping emitters discard the residual time at the last frame. */
static inline void draw_sprite_key(SpriteFrameCursor *st, ShapeAnimation *anim,
                                   SpriteDraw *draw, int loop)
{
    ShapeFrame *key = &anim->frames[st->frame];
    draw->packet = op_shape_draw((u8 *)anim + key->offset, draw);
    st->timer += 0x100;
    if ((s32)st->timer >= key->duration) {
        st->timer -= key->duration;
        st->frame++;
        if (loop && (s32)st->frame >= anim->packetCount) {
            st->frame = 0;
            st->timer = 0;
        }
    }
}

static inline int step_sprite_animation(SpriteFrameCursor *st, ShapeAnimation *anim,
                                        SpriteDraw *draw, int loop)
{
    if ((s32)st->frame >= anim->packetCount) {
        return 0;
    }
    draw_sprite_key(st, anim, draw, loop);
    return 1;
}

#endif
