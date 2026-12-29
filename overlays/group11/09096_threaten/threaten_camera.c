#include "common.h"
#include "shared/battle/resident_api.h"
#include "threaten_hit.h"



void threaten_set_camera_buf(void)
{
    MsEffectSetCameraBuf(0, (g_target_new_status_flags >> 11) & 1);
    MsEffectSetCameraBuf(1, g_hit_delay_frames[effect_get_caster_chr_id()]);
}
