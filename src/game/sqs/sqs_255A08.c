/* tu_279 0x255a08-0x255ea4: low; unk_255A08 (config/tu_map.tsv) */
/* LZ decompressors for files packed with method 1 or 2: both for data in one piece, and method 1 also for data in two
 * pieces. cd_decode_data in libmscd.c uses the two-piece form to unpack a large file in place in its destination
 * buffer, with the last packed bytes set aside in the read buffer. The PS2 build takes the original assembly; the C
 * versions for other compilers are in sa_lz_c.h. The two-piece form of method 2 is in sqs_255EA4.c. */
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
