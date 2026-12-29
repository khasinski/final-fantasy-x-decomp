#ifndef OVERLAYS_TYPES_UNKFD40INNER_H
#define OVERLAYS_TYPES_UNKFD40INNER_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad0[0x1E];
    u16 unk1E;
    u8 pad20[4];
    u32 unk24;
    u32 unk28;
    u16 unk2C;
    u16 unk2E;
} UnkFD40Inner;

#endif
