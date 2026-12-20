#ifndef FFX_P8_TASK_VECTOR_H
#define FFX_P8_TASK_VECTOR_H

#include "vu0.h"

/* Copy one aligned vector in the 09392 and 09397 effect tasks. */
static __inline__ void P8CopyTaskVector(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#endif
