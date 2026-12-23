#include "common.h"
#include "ovl_resident.h"

typedef struct {
    unsigned long q[22];
} Copy176_09229_04f8;

extern Copy176_09229_04f8 g_GsEnvInitPacket;
extern Copy176_09229_04f8 D_01B01880;

void earthquake_restore_gs_env(void)
{
    D_01B01880 = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(&D_01B01880, 11, 1, 0);
}
