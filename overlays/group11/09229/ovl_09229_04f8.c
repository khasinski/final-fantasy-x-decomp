#include "common.h"
#include "ovl_resident.h"

typedef struct {
    unsigned long q[22];
} Copy176_09229_04f8;

extern Copy176_09229_04f8 g_GsEnvInitPacket;
extern Copy176_09229_04f8 g_gs_env_restore_packet;

void earthquake_restore_gs_env(void)
{
    g_gs_env_restore_packet = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(&g_gs_env_restore_packet, 11, 1, 0);
}
