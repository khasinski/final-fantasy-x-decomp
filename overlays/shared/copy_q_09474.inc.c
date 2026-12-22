/* One function shared by containers 09474, 09644: the includer defines SHARED_FN and declares the types and externs. */
#include "vu0.h"

static __inline__ void SHARED_FN(void *dst, void *src)
{
    /* DEBT(REG): Keep d in $3 to avoid an extra move. */
    register void *d __asm__("$3") = dst;
    MMI_COPY_LQ_A3_SRC(src);
    MMI_COPY_SQ_A3(d);
}
