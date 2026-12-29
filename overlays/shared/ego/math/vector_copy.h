#ifndef FFX_EGO_VECTOR_COPY_H
#define FFX_EGO_VECTOR_COPY_H

#include "vu0.h"
#include "shared/ego/effect_scheduler.h"

/* Position and rotation nodes both store their four components in one aligned EE quadword. */
static inline void ego_copy_vector(void *dst, const void *src)
{
#if defined(_R5900) || defined(__R5900__)
    u_long128 *out = dst;
    const u_long128 *in = src;

    *out = *in;
#else
    vu0m_copy(dst, src);
#endif
}

/* A root has no parent. The EE copies all four words, including the
 * last lane at +0x12C. A host pointer may be wider than that lane. */
static inline void ego_root_rotation(EgoStdMat *mat)
{
#if defined(_R5900) || defined(__R5900__)
    ego_copy_vector(&mat->rot, &mat->rotationNode->v);
#else
    mat->rot.x = mat->rotationNode->v.x;
    mat->rot.y = mat->rotationNode->v.y;
    mat->rot.z = mat->rotationNode->v.z;
#endif
}

#endif
