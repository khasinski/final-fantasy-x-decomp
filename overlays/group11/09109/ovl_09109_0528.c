/* Shared setup helper (80 B, 09109 @ 0x01B00528, 09097 @ 0x01B00540). */

#include "common.h"
#include "ovl_resident.h"

extern int g_hdr_210;
extern int g_tbl_40[];

extern int effect_get_caster_chr_id(void);

void provoke_set_camera_buf(void)
{
    MsEffectSetCameraBuf(0, (g_hdr_210 >> 10) & 1);
    MsEffectSetCameraBuf(1, g_tbl_40[effect_get_caster_chr_id()]);
}
