#ifndef OVL_TYPES_MSGB860_H
#define OVL_TYPES_MSGB860_H

#include "shared/ego/ego.h"

typedef struct MsgB860 MsgB860;
typedef struct NodeB860 NodeB860;

struct NodeB860 {
    EgoClass *klass;  /* 0x00 */
    u8 pad04[0x04]; /* 0x04 */
    NodeB860 *next; /* 0x08 */
    u8 pad0C[0x04]; /* 0x0C */
    NodeB860 *first;/* 0x10 */
    u8 pad14[0x06]; /* 0x14 */
    u8 tag;         /* 0x1A */
    u8 pad1B;       /* 0x1B */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    float f38;      /* 0x38 */
    float f3C;      /* 0x3C */
    u8 flags;       /* 0x40 */
};

struct MsgB860 {
    NodeB860 *node;
    u8 flags;
    u8 tag;
};

#endif /* OVL_TYPES_MSGB860_H */
