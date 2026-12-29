#ifndef OVERLAYS_TYPES_LINKOBJ_H
#define OVERLAYS_TYPES_LINKOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct LinkObj {
    u8 pad00[0x150];
    s32 handle;
    s32 kind;
} LinkObj;

#endif
