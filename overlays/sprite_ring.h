#ifndef FFX_SPRITE_RING_H
#define FFX_SPRITE_RING_H

#include "p6_overlay.h"

typedef struct {
    u16 frame;
    u16 timer;
} SpriteFrameCursor;

typedef struct {
    s16 off;
    s16 dur;
    s8 flags;
    u8 pad05[3];
} SpriteKey;

typedef struct {
    u8 pad00[0x06];
    s16 count;
    u8 pad08[0x08];
    SpriteKey frames[0];
} SpriteAnimation;

typedef struct {
    float pos[4];
    SpriteFrameCursor anim;
    float vx;
    float vy;
    float vz;
    float baseScale;
    u32 animationIndex;
    union {
        u32 color;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } rgba;
    } c;
    float growth;
    u32 rot;
    u8 active;
    u8 pad35[11];
} SpriteParticle; /* Each ring entry occupies 0x40 bytes. */

typedef struct {
    P6Node node;
    u16 capacity, stride;
    SpriteParticle *storage;
    SpriteParticle *p[2];
    u16 n[2];
    u16 writeIndex, usedCount, readIndex;
    u8 pad36[2];
} SpriteRing;

typedef struct {
    SpriteRing *ring;
    u16 n;
    u16 out_n[2];
    u16 pad0A;
    SpriteParticle *out_p[2];
} SpriteSpawnBatch;

typedef struct {
    u16 h00;
    u16 h02;
    u32 color;
    unsigned long u08;
    void *p10;
    void *packet;
    u8 b18;
    u8 pad19[0x03];
    void *p1C;
    u8 pad20[0x10];
} SpriteDraw;

extern void *func_002CD590(void *data, SpriteDraw *spr);

static inline int step_sprite_animation(SpriteFrameCursor *st, SpriteAnimation *anim, SpriteDraw *spr)
{
    u16 frame = st->frame;
    SpriteKey *f;
    if ((s32)frame >= anim->count) {
        return 0;
    }
    f = &anim->frames[frame];
    spr->packet = func_002CD590((u8 *)anim + f->off, spr);
    st->timer += 0x100;
    if ((s32)st->timer >= f->dur) {
        st->timer -= f->dur;
        st->frame++;
    }
    return 1;
}

#endif
