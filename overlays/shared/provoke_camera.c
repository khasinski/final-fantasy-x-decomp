/* Shared setup helper (80 B, 09109 @ 0x01B00528, 09097 @ 0x01B00540). */

#include "common.h"
#include "shared/battle/resident_api.h"

extern int g_target_new_status_flags;
extern int g_hit_delay_frames[];

extern int effect_get_caster_chr_id(void);

void provoke_set_camera_buf(void)
{
    MsEffectSetCameraBuf(0, (g_target_new_status_flags >> 10) & 1);
    MsEffectSetCameraBuf(1, g_hit_delay_frames[effect_get_caster_chr_id()]);
}
