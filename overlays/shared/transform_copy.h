#ifndef FFX_TRANSFORM_COPY_H
#define FFX_TRANSFORM_COPY_H

#include "shared/ego/node/attach.h"
#include "shared/ego/effect_scheduler.h"

/* Attach a transform to the scene and copy three matrices and scale. */
typedef struct {
    EgoStdMat *target;
    EgoNode *parent;
    EgoStdMat *source;
} TransformCopy;

void EgoFixMat_init(TransformCopy *args);

static inline EgoFloat4 *copy_transform_vector(EgoFloat4 *dst, EgoFloat4 *src)
{
    sceVu0CopyVector(dst, src);
    return dst;
}

#endif
