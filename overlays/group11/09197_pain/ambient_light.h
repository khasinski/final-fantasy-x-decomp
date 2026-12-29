#ifndef OVL_09197_BG_AMBIENT_H
#define OVL_09197_BG_AMBIENT_H

#include "shared/ego/node/node.h"

/* Background ambient color offset node (EgoBgAmb) in 09197 (Pain). */
typedef struct EgoBgAmb {
    EgoNode node;       /* 0x00 */
    u8 pad1C[4];
    float current[4];   /* 0x20 */
    float target[4];    /* 0x30 */
    float delta[4];     /* 0x40 */
    float step;         /* 0x50 */
    float progress;     /* 0x54 */
    int smooth;         /* 0x58 */
    u8 pad5C[4];
} EgoBgAmb;

#if defined(__R5900__)
typedef char EgoBgAmbLayout[
    offsetof(EgoBgAmb, current) == 0x20 &&
    offsetof(EgoBgAmb, target) == 0x30 &&
    offsetof(EgoBgAmb, delta) == 0x40 &&
    offsetof(EgoBgAmb, step) == 0x50 &&
    offsetof(EgoBgAmb, progress) == 0x54 &&
    offsetof(EgoBgAmb, smooth) == 0x58 &&
    sizeof(EgoBgAmb) == 0x60 ? 1 : -1];
#endif

#endif /* OVL_09197_BG_AMBIENT_H */
