#ifndef FFX_CHARACTER_NODE_INIT_H
#define FFX_CHARACTER_NODE_INIT_H

#include "common.h"

/* Passed through the P6 attach callback to the new character node. */
typedef struct {
    void *object;
    void *parent;
    s32 characterId;
    u8 flags;
} CharacterNodeInit;

#endif
