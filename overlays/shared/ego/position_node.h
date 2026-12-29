#ifndef OVL_09339_EGO_OPTPOS_H
#define OVL_09339_EGO_OPTPOS_H

#include "shared/ego/node/node.h"

struct Chr;

typedef struct {
    EgoNode node;       /* 0x00 */
    u8 pad1C[0x04];
    float pos[4];       /* 0x20 */
    struct Chr *chr;    /* 0x30 */
    u32 optIndex;       /* 0x34 */
} EgoOptpos;

typedef struct {
    EgoOptpos *obj;
    EgoNode *parent;
    struct Chr *chr;
    u32 optIndex;
} EgoOptposInit;

typedef struct {
    EgoOptpos *obj;
    u8 flag;
} EgoOptposVisit;

#if defined(__R5900__)
typedef char check_09339_optpos_layout[
    offsetof(EgoOptpos, pos) == 0x20 &&
    offsetof(EgoOptpos, chr) == 0x30 &&
    offsetof(EgoOptpos, optIndex) == 0x34 ? 1 : -1];
#endif

#endif /* OVL_09339_EGO_OPTPOS_H */
