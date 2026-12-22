/* tu_279 0x255a08-0x255ea4: low; unk_255A08 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"


#if defined(_R5900) || defined(__R5900__)
INCLUDE_HASM("game/sqs/sqs_255A08", sa_meth01dec);

INCLUDE_HASM("game/sqs/sqs_255A08", sa_meth02dec);

INCLUDE_HASM("game/sqs/sqs_255A08", sa_meth01dec_split);
#else
#include "sa_lz_c.h"

int sa_meth01dec(const u8 *src, u8 *dst, s32 *size)
{
    return saLzDecodeWhole(src, dst, size, 3);
}

int sa_meth02dec(const u8 *src, u8 *dst, s32 *size)
{
    return saLzDecodeWhole(src, dst, size, 4);
}

int sa_meth01dec_split(u8 *src, u8 *dst, int length, u8 *next)
{
    return saLzDecodeSplit(src, dst, length, next, 3);
}
#endif
