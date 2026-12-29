#ifndef FFX_PARTICLE_SLOT_H
#define FFX_PARTICLE_SLOT_H

#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/vec4.h"

/* Copies of the three aligned vectors in the effect definition. */
typedef struct ParticlePose {
    Vec4 position;
    s32 angles[4];
    float scale[4];
} __attribute__((aligned(16))) ParticlePose;

typedef struct ScriptWork ScriptWork;

/* A nonnegative status counts down to startup. Negative slots run unless idle. */
enum {
    PPP_SLOT_IDLE = -0x1000,
    PPP_STOP_NONE = 0,
    PPP_STOP_REQUESTED = 1,
    PPP_STOP_AFTER_START = 2
};

enum {
    FP_STATE_MISSING = -1,
    FP_STATE_INACTIVE = 0,
    FP_STATE_ACTIVE = 1,
    FP_STATE_STOPPING = 2
};

/* Only nonzero effect IDs consume bits, in PDT order. The writer clears
 * the next byte as soon as the current byte fills. */
enum {
    FP_SAVE_ACTIVE_BIT = 0,
    FP_SAVE_HIDDEN_BIT = 1,
    FP_SAVE_BITS_PER_EFFECT = 2
};

typedef struct FieldParticleSnapshot {
    u8 packed[0x100];
} FieldParticleSnapshot;

typedef struct PppMngFull {
    s32 status;
    s32 duration;
    s32 currentTime;
    s32 previousTime;
    s32 step;
    s32 callbackCount;
    s32 count;                 /* runtime classes */
    u8 looping;
    u8 stopMode;
    u16 slotIndex;             /* ABM uses this as an active flag on its standalone slot */
    float bounds[3];
    struct T6_PrDef *firstDefinition;
    ScriptWork *list;
    DISC_WORD(struct T6_PrOps) *callbacks;
    DISC_WORD(struct T6_PrDef) *definitions;
    struct T6_PrCls *classes;
    ParticlePose pose;
    u16 scale[4];              /* 4.12 fixed-point colour multipliers */
    u32 specular;
    u8 pad7C[4];
} Slot80;

/* Header of a particle file. */
typedef struct HeapCfg {
    u8 b0;
    u8 heapPages;
    u8 bufTier;
    u8 pad3;
    u16 count;
    u16 partCount;
    u16 resourceCount;
    u16 animationCount;
    u16 groupCount;
    u8 padE[2];
    DISC_WORD(DISC_WORD(struct PppPdt)) parts;
    DISC_WORD(struct T6_LtRes) res;
    DISC_WORD(DISC_WORD(struct ShapeAnimation)) tbl;
    DISC_WORD(struct T6_LtGrp) grp;
} HeapCfg;

/* Entry of the particle program table; parts is the HeapCfg field of the same name. */
#define PARTICLE_PART(parts, index) DISC_PTR(struct PppPdt, DISC_PTR(DISC_WORD(struct PppPdt), parts)[index])

#endif
