#ifndef FFX_P6_RING_H
#define FFX_P6_RING_H

#include "ego_attach.h"

/* A reservation can split at the end of storage. */
typedef struct {
    EgoRing *ring;
    u16 count;
    u16 lengths[2];
    u16 pad0A;
    u8 *segments[2];
} EgoReservation;

typedef struct {
    EgoRing ring;
    EgoNode *source;
} EgoSourceRing;

#endif
