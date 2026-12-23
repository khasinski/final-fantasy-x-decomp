#include "common.h"
#include "ovl_resident.h"
#include "externs.h"



void threaten_set_camera_buf(void)
{
    MsEffectSetCameraBuf(0, (D_01B001E8 >> 11) & 1);
    MsEffectSetCameraBuf(1, D_01B00040[effect_get_caster_chr_id()]);
}
