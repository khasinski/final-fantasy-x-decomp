#ifndef FFX_SEEDED_TRAIL_H
#define FFX_SEEDED_TRAIL_H

#include "effect_motion_types.h"

/* Each sample becomes drawable only after its first position update. */
typedef struct {
    ShapePlayer animation;
    EffectVec position[32];
    ShapeColor startColor, endColor;
    float startScale, endScale;
    float spacing;
    int seed;           /* 0x224 */
    int head;
    int steps;
    s8 valid[32];       /* 0x230 */
} SeededTrail;

extern int func_002EFD78(void);

static inline void ResetSeededTrail(SeededTrail *trail)
{
    u8 *sample;
    int i;

    trail->endColor.packed = 0;
    trail->head = 0;
    trail->startColor.packed = 0x80808080;
    trail->startScale = 1.0f;
    trail->endScale = 1.0f;
    trail->seed = (u16)func_002EFD78();
    sample = (u8 *)trail + sizeof(*trail) - 1;
    for (i = sizeof(trail->valid) - 1; i >= 0; i--) {
        *sample-- = 0;
    }
}

static inline void *SeededTrailImage(SeededTrail *trail, int seed)
{
    ShapeAnimation *data = trail->animation.data;
    int index = (seed % data->packetCount) + trail->animation.frame;
    if (index >= data->packetCount) {
        index -= data->packetCount;
    }
    return (u8 *)data + ShapePlayerFrame(data, index)->offset;
}

#endif
