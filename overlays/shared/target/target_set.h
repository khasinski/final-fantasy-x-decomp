#ifndef FFX_TARGET_SET_H
#define FFX_TARGET_SET_H

#include "common.h"
#include "shared/battle/effect_types.h"

/* Target set of the running effect (file09053: g_targets, .bss). */
typedef struct P7Targets {
    int chr;            /* 0x000 effect owner (MsGetEff2Chr) */
    int count;          /* 0x004 number of targets */
    u8 *list;           /* 0x008 target chr ids (MsGetTargetList result or ids[]) */
    int mode;           /* 0x00C 0: battle chr ids, 1: ids[] / handles[] set by effect_targets_init_field */
    struct Chr *handle; /* 0x010 owner handle */
    u8 ids[48];         /* 0x014 */
    sptr handles[48];   /* 0x044 indexed by chr id: handles, Chr * (the loop over `count` loads it again after each store) */
    P8Dmg dmg[8];       /* 0x104 indexed by target list position */
    int total;          /* 0x1E4 sum of damage amounts */
    int arg;            /* 0x1E8 */
} P7Targets;

extern P7Targets g_targets;

#endif
