#ifndef OVERLAYS_TYPES_OBJA000_H
#define OVERLAYS_TYPES_OBJA000_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    EgoNode node;
    u8 pad1C[0x14];
    void *p30;
    void *p34;
    int w38;
    int w3C;
    int w40;
    u8 pad44[0x0C];
    u8 b50;
    u8 b51;
    u8 b52;
} ObjA000;

#endif
