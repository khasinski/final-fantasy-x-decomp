#ifndef OVL_09341_EGO_CHR_MAT2_H
#define OVL_09341_EGO_CHR_MAT2_H

#include "shared/ego/effect_scheduler.h"
#include "shared/ego/character/effect_character.h"

/* Matrix with the position and yaw of a battle character, scale 0.001 (class EgoChrMat2). */
typedef struct EgoChrMat2 {
    EgoStdMat base;             /* 0x000: position, scale and rotation nodes are 0 */
    EgoChr *character;          /* 0x150 */
    u8 pad154[0x0C];
} EgoChrMat2;

typedef struct EgoChrMat2Init {
    EgoChrMat2 *obj;
    EgoNode *parent;
    EgoChr *character;
} EgoChrMat2Init;

#if defined(__R5900__)
typedef char EgoChrMat2Layout[
    offsetof(EgoChrMat2, character) == 0x150 &&
    sizeof(EgoChrMat2) == 0x160 ? 1 : -1];
#endif

#endif /* OVL_09341_EGO_CHR_MAT2_H */
