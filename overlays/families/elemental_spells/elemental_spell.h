#ifndef ELEMENTAL_SPELL_H
#define ELEMENTAL_SPELL_H

#include "shared/ego/effect_scheduler.h"

/* A one-particle spell. Water, Watera and underwater Fira allocate the
 * scale first. Firaga and Waterga allocate the position first. The update
 * tasks use the same timer and state in both layouts. */
typedef struct {
    EgoTask task;              /* 0x000 */
    u8 pad18[8];
    EgoNdPart particle;        /* 0x020 */
    EgoVec vectors[2];         /* 0x120 and 0x150 */
    EgoStdMat transform;       /* 0x180 */
    float elapsed;             /* 0x2D0, seconds */
    u16 state;                 /* 0x2D4 */
} ElementalSpell;

#if defined(__R5900__)
typedef char ElementalSpellLayout[
    offsetof(ElementalSpell, particle) == 0x20 &&
    offsetof(ElementalSpell, vectors[0]) == 0x120 &&
    offsetof(ElementalSpell, vectors[1]) == 0x150 &&
    offsetof(ElementalSpell, transform) == 0x180 &&
    offsetof(ElementalSpell, elapsed) == 0x2D0 &&
    offsetof(ElementalSpell, state) == 0x2D4 &&
    sizeof(ElementalSpell) == 0x2E0 ? 1 : -1];
#endif

#endif /* ELEMENTAL_SPELL_H */
