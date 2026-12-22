/* Shared setup helper (80 B, 09109 @ 0x01B00528, 09097 @ 0x01B00540). */

#include "common.h"
#include "ovl_resident.h"

extern int g_hdr_210;
extern int g_tbl_40[];

extern int fn_0a38(void);

void ovl_09109_0528(void)
{
    MsEffectSetCameraBuf(0, (g_hdr_210 >> 10) & 1);
    MsEffectSetCameraBuf(1, g_tbl_40[fn_0a38()]);
}
