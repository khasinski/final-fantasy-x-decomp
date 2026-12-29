#include "common.h"
#include "ffx/gs_env.h"
#include "shared/battle/resident_api.h"

extern GsEnvPacket g_gs_env_restore_packet;

void earthquake_restore_gs_env(void)
{
    g_gs_env_restore_packet = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(&g_gs_env_restore_packet, 11, 1, 0);
}
