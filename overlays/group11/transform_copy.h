#ifndef FFX_TRANSFORM_COPY_H
#define FFX_TRANSFORM_COPY_H

#include "p6_overlay.h"

/* Attach a transform to the scene and copy three matrices and scale. */
typedef struct {
    EgoStdMat *target;
    EgoNode *parent;
    EgoStdMat *source;
} TransformCopy;

void EgoFixMat_init(TransformCopy *args);

#endif
