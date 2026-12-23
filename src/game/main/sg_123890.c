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

/* The next routine starts on a 16-byte boundary. */
__asm__(".align 4");
