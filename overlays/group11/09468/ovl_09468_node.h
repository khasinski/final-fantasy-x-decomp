#ifndef OVL_09468_NODE_H
#define OVL_09468_NODE_H

#include "ego.h"
#include "particle_node_config.h"
#include "ffx/script_slot.h"

typedef struct {
    u8 pad00[0xA0];
    float mtx[16];          /* 0xA0 */
    u8 padE0[0x50];
    float vec130[3];        /* 0x130 */
    float f13C;             /* 0x13C */
} Ovl9468Owner;

typedef struct Ovl9468Node Ovl9468Node;
struct Ovl9468Node {
    EgoClass *klass;             /* 0x00 */
    Ovl9468Node *prev;      /* 0x04 */
    Ovl9468Node *next;      /* 0x08 */
    Ovl9468Node *tail;      /* 0x0C */
    Ovl9468Node *head;      /* 0x10 */
    Ovl9468Node *parent;    /* 0x14 */
    u16 child_cnt;          /* 0x18 */
    u8 b1A;                 /* 0x1A */
    u8 b1B;                 /* 0x1B */
    u8 pad1C[4];            /* 0x1C */
    float pos20[4];         /* 0x20 */
    float col30[4];         /* 0x30 */
    float dst40[4];         /* 0x40 */
    Ovl9468Owner *owner;    /* 0x50 */
    HeapMgr *mgr;           /* 0x54 */
    u8 pad58[8];            /* 0x58 */
    Slot80 particle;        /* 0x60 */
    PartCallback *partCallbacks;              /* 0xE0 */
    s16 framesLeft;         /* 0xE4 */
    s16 duration;           /* 0xE6 */
    u32 flags;              /* 0xE8 */
    int delay;              /* 0xEC */
    s32 callbackId;         /* 0xF0 */
    int wF4;                /* 0xF4 */
    void *wF8;              /* 0xF8 */
};

typedef struct { Ovl9468Node *obj; int val; } MsgSet;
typedef struct { Ovl9468Node *obj; void *vec; u16 h08; } Msg2A18;
typedef struct { Ovl9468Node *obj; Ovl9468Node *parent; Ovl9468Owner *owner; ParticleNodeConfig *cfg; HeapMgr *mgr; int idx; } Msg2AC8;
typedef struct { Ovl9468Node *obj; } MsgObj;

#endif
