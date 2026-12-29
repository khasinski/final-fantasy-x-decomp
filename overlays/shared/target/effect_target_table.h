#ifndef FFX_EFFECT_TARGET_TABLE_H
#define FFX_EFFECT_TARGET_TABLE_H

#include "common.h"

/* The start of P8Targets, for scenes that enter their own characters as targets. The handles are numbers of pointer
 * size as there: with pointers the compiler moves the store of `count` in front of them. */
typedef struct {
    int chr;
    int count;
    u8 *list;
    int mode;
    void *handle;
    u8 ids[48];
    uptr handles[48];           /* indexed by chr id */
} EffectTargetTable;

#endif
