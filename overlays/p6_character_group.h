#ifndef FFX_P6_CHARACTER_GROUP_H
#define FFX_P6_CHARACTER_GROUP_H

#include "p6_overlay.h"
#include "effect_character.h"

typedef struct {
    P5Chr character;
    u8 pad9C[4];
} P6ChrSlot;

typedef struct {
    P6ChrSlot *slot;
    P6Node *parent;
    int id;
    u8 flags;
} P6ChrSlotArg;

typedef struct {
    P6Node node;
    u8 pad1C[4];
    P6ChrSlot slots[8];
    int count;
    u8 *ids;
    void *context;
    int sourceId;
    u8 flags;
} P6ChrGroup;

typedef struct {
    P6ChrGroup *group;
    P6Node *parent;
    int sourceId;
    void *context;
    u8 flags;
} P6ChrGroupArg;

typedef struct {
    P6Node30 scl[8];
    P6Node30 pos[8];
} P6GroupNodes;

typedef struct {
    P6Node node;
    u8 pad1C[4];
    P6ChrSlot slots[64];
    int count;
    u8 *ids;
    void *context;
    int sourceId;
    u8 flags;
} P6ChrGroup64;

typedef struct {
    P6ChrGroup64 *group;
    P6Node *parent;
    int sourceId;
    void *context;
    u8 flags;
} P6ChrGroupArg64;

typedef struct {
    P6Node30 scl[64];
    P6Node30 pos[64];
} P6GroupNodes64;

/* DEBT(ORDER): Add the variable stride before the fixed node prefix so
 * EE GCC can fold the latter into a load or a call delay slot. */
#define P6_GROUP_SLOT(group, index) \
    ((P6ChrSlot *)((u8 *)(group) + (index) * sizeof(P6ChrSlot) + (int)&((P6ChrGroup *)0)->slots))

typedef struct {
    P6Node30 position;
    u8 pad30[4];
    float off_y;
    u8 pad38[0x0C];
    u8 mode;
    u8 pad45[0x0B];
} P6PosNode50;

/* Each tick advances both clocks and may start the next target. */
typedef struct P6GroupEffect {
    EgoTask task;
    u32 state;
    float elapsed;
    float elapsed20;
    int index;
    int frame;
} P6GroupEffect;

typedef struct {
    P6TaskObj *task;
    P6GroupEffect *effect;
} P6GroupCallback;

typedef struct {
    u8 pad00[0x38];
} P6MotionSlot;

typedef struct {
    P6MotionSlot *obj;
    P6Node *parent;
    P6Obj150 *transform;
    void *data;
    void *resource;
    int mode;
} P6GroupMotion;

/* The 64-target controller passes the data before the transform. */
typedef struct {
    P6MotionSlot *obj;
    P6Node *parent;
    void *data;
    P6Obj150 *transform;
    void *resource;
    int mode;
} P6GroupMotion64;

typedef struct {
    void *obj;
    int mode;
    float step;
    float value;
} P6GroupFade;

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
} P6FadeObj;

#endif
