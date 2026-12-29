#ifndef FFX_PARTICLE_BINDINGS_H
#define FFX_PARTICLE_BINDINGS_H

#include "ffx/types.h"
#include "ffx/script_slot.h"

typedef struct {
    unsigned short key;
    unsigned short callbackIndex;
    /* Nonzero entries select bytes relative to ScriptWork.data. */
    unsigned short offsets[13];
    unsigned char pad1E[0x22];
} PartBinding;

typedef struct {
    struct PppMngFull *owner;
    void *reserved;
    void *data[13];
} PartPointers;

/* A zero offset leaves the previous binding intact. */
static inline void bindPartData(PartPointers *dst, ScriptWork *work, const PartBinding *binding)
{
    if (binding->offsets[0] != 0) {
        dst->data[0] = work->data + binding->offsets[0];
    }
    if (binding->offsets[1] != 0) {
        dst->data[1] = work->data + binding->offsets[1];
    }
    if (binding->offsets[2] != 0) {
        dst->data[2] = work->data + binding->offsets[2];
    }
    if (binding->offsets[3] != 0) {
        dst->data[3] = work->data + binding->offsets[3];
    }
    if (binding->offsets[4] != 0) {
        dst->data[4] = work->data + binding->offsets[4];
    }
    if (binding->offsets[5] != 0) {
        dst->data[5] = work->data + binding->offsets[5];
    }
    if (binding->offsets[6] != 0) {
        dst->data[6] = work->data + binding->offsets[6];
    }
    if (binding->offsets[7] != 0) {
        dst->data[7] = work->data + binding->offsets[7];
    }
    if (binding->offsets[8] != 0) {
        dst->data[8] = work->data + binding->offsets[8];
    }
    if (binding->offsets[9] != 0) {
        dst->data[9] = work->data + binding->offsets[9];
    }
    if (binding->offsets[10] != 0) {
        dst->data[10] = work->data + binding->offsets[10];
    }
    if (binding->offsets[11] != 0) {
        dst->data[11] = work->data + binding->offsets[11];
    }
    if (binding->offsets[12] != 0) {
        dst->data[12] = work->data + binding->offsets[12];
    }
}

#endif
