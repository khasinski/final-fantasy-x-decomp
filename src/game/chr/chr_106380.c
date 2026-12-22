/* tu_005 0x106380-0x106440: medium; unk_106380 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void Ch_SysSetCameraMatrix(Blk64 *src)
{
    g_ChrCameraMatrix = *src;
}

void Ch_SysSetScreenMatrix(Blk64 *src)
{
    g_ChrScreenMatrix = *src;
}

Blk64 *Ch_SysGetScreenMatrixPtr(void)
{
    return &g_ChrScreenMatrix;
}

Blk64 *Ch_SysGetCameraMatrixPtr(void)
{
    return &g_ChrCameraMatrix;
}
