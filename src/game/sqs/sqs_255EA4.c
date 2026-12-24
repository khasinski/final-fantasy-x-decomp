/* tu_280 0x255ea4-0x256098: high; unk_255EA4 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"


#if defined(_R5900) || defined(__R5900__)
INCLUDE_HASM("game/sqs/sqs_255EA4", sa_meth01dec_split_check_end);

INCLUDE_HASM("game/sqs/sqs_255EA4", sa_meth02dec_split);

INCLUDE_HASM("game/sqs/sqs_255EA4", sa_meth02dec_split_check_end);
#else
#include "sa_lz_c.h"

/* The step after each byte in sa_meth01dec_split. The original has its arguments and results in $a0, $a2, $a3 and $t0;
 * here the decompressors use the inline function. */
void sa_meth01dec_split_check_end(SaLzInput *in)
{
    saLzCheckEnd(in);
}

int sa_meth02dec_split(u8 *src, u8 *dst, int length, u8 *next)
{
    return saLzDecodeSplit(src, dst, length, next, 4);
}

/* The same as sa_meth01dec_split_check_end, for sa_meth02dec_split */
void sa_meth02dec_split_check_end(SaLzInput *in)
{
    saLzCheckEnd(in);
}
#endif
