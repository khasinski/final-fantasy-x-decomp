/* Returns the current position and normal tables that sg_123844.c has set. ch_113938.c stores both in the header of
 * an effect packet, as offsets from the header. */
#include "common.h"
#include "ffx/chr_cmd.h"

sptr sg_getvtex(void)
{
    return g_SgVtexTable;
}

sptr sg_getnorm(void)
{
    return g_SgNormTable;
}
