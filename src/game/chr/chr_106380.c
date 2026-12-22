/* tu_005 0x106380-0x106440: medium; unk_106380 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void Ch_SysSetCameraMatrix(Blk64 *src)
{
    D_0057E8B0 = *src;
}

void Ch_SysSetScreenMatrix(Blk64 *src)
{
    D_0057E8F0 = *src;
}

Blk64 *Ch_SysGetScreenMatrixPtr(void)
{
    return &D_0057E8F0;
}

Blk64 *Ch_SysGetCameraMatrixPtr(void)
{
    return &D_0057E8B0;
}
