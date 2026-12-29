#ifndef FFX_W0_H

#define FFX_W0_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Chr.flags is a 64-bit word; n is one of enum ChrFlagBit. */
#define FLAGS_BIT(c, n) ((s32)((c)->flags.raw >> (n)) & 1)

#define FLAGS_SET(c, n, v) \
    ((c)->flags.raw = ((c)->flags.raw & ~(1L << (n))) | ((s64)((v) & 1) << (n)))

#endif /* FFX_W0_H */
