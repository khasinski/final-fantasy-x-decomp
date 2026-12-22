#ifndef FFX_P6_CHARACTER_GROUP_H
#define FFX_P6_CHARACTER_GROUP_H

#include "p6_overlay.h"
#include "effect_character.h"

typedef struct {
    EgoChr character;
    u8 pad9C[4];
} EgoChrSlot;

typedef struct {
    EgoChrSlot *slot;
    EgoNode *parent;
    int id;
    u8 flags;
} EgoChrSlotArg;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoChrSlot slots[8];
    int count;
    u8 *ids;
    void *context;
    int sourceId;
    u8 flags;
} EgoTgts;

typedef struct {
    EgoTgts *group;
    EgoNode *parent;
    int sourceId;
    void *context;
    u8 flags;
} EgoTgtsInit;

typedef struct {
    EgoVec scl[8];
    EgoVec pos[8];
} EgoGroupNodes;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoChrSlot slots[64];
    int count;
    u8 *ids;
    void *context;
    int sourceId;
    u8 flags;
} EgoTgts64;

typedef struct {
    EgoTgts64 *group;
    EgoNode *parent;
    int sourceId;
    void *context;
    u8 flags;
} EgoTgtsInit64;

typedef struct {
    EgoVec scl[64];
    EgoVec pos[64];
} EgoGroupNodes64;

/* DEBT(ORDER): Add the variable stride before the fixed node prefix so
 * EE GCC can fold the latter into a load or a call delay slot. */
#define P6_GROUP_SLOT(group, index) \
    ((EgoChrSlot *)((u8 *)(group) + (index) * sizeof(EgoChrSlot) + offsetof(EgoTgts, slots)))

typedef struct {
    EgoVec position;
    u8 pad30[4];
    float off_y;
    u8 pad38[0x0C];
    u8 mode;
    u8 pad45[0x0B];
} EgoPosNode50;

/* Each tick advances both clocks and may start the next target. */
typedef struct EgoGroupEffect {
    EgoTask task;
    u32 state;
    float elapsed;
    float elapsed20;
    int index;
    int frame;
} EgoGroupEffect;

typedef struct {
    EgoTask *task;
    EgoGroupEffect *effect;
} EgoGroupCallback;

typedef struct {
    u8 pad00[0x38];
} EgoMotionSlot;

typedef struct {
    EgoMotionSlot *obj;
    EgoNode *parent;
    EgoStdMat *transform;
    void *data;
    void *resource;
    int mode;
} EgoGroupMotion;

/* The 64-target controller passes the data before the transform. */
typedef struct {
    EgoMotionSlot *obj;
    EgoNode *parent;
    void *data;
    EgoStdMat *transform;
    void *resource;
    int mode;
} EgoGroupMotion64;

typedef struct {
    void *obj;
    int mode;
    float step;
    float value;
} EgoGroupFade;

typedef struct {
    u8 pad00[0x30];
    float f30;              /* 0x30 */
    float f34;              /* 0x34 */
    float f38;              /* 0x38 */
    u8 pad3C[0x24];
    float f60;              /* 0x60 */
    float f64;              /* 0x64 */
    float f68;              /* 0x68 */
    float f6C;              /* 0x6C */
} EgoFadeObj;

#endif
