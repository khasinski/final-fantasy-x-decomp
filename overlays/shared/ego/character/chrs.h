#ifndef FFX_EGO_CHRS_H
#define FFX_EGO_CHRS_H

#include "shared/ego/node/node.h"
#include "shared/character/effect_character.h"

/* Characters of the battle (MsGetBattleList), each with its own EgoChr block.
 * Used in 09245, 09247, 09316, 09317 (class "EgoChrs", separate from EgoTgts). */
typedef struct EgoChrs {
    EgoNode node;               /* 0x000 */
    u8 pad1C[4];
    EgoChr chrs[8];             /* 0x020 */
    int count;                  /* 0x520 */
    int listMode;               /* 0x524: MsGetBattleList mode */
    int casterId;               /* 0x528 */
} EgoChrs;                      /* 0x530 */

typedef struct EgoChrsInit {
    EgoChrs *group;
    EgoNode *parent;
    int casterId;
    int listMode;
} EgoChrsInit;

#if defined(__R5900__)
typedef char EgoChrsLayout[
    offsetof(EgoChrs, chrs) == 0x020 &&
    offsetof(EgoChrs, count) == 0x520 &&
    offsetof(EgoChrs, listMode) == 0x524 &&
    offsetof(EgoChrs, casterId) == 0x528 &&
    sizeof(EgoChrs) == 0x530 ? 1 : -1];
#endif

#endif /* FFX_EGO_CHRS_H */
