#ifndef OVERLAYS_TYPES_BONEPOSITIONMESSAGE_H
#define OVERLAYS_TYPES_BONEPOSITIONMESSAGE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    EgoChr *object;
    s32 bone;
    float *position;
} BonePositionMessage;

#endif
