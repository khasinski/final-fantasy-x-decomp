/* One function shared by containers 09474, 09644: the includer defines SHARED_FN and declares the types and externs. */
#include "vu0.h"

static __inline__ void SHARED_FN(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
