/* 09097 ready check (60 B, 09097 @ 0x01B00590). */

#include "common.h"

extern int effect_get_caster_chr_id(void);
extern int MsVoiceStandby(void);

int provoke_voice_ready_poll(void)
{
    if (effect_get_caster_chr_id() == 0) {
        if (MsVoiceStandby() != 0) {
            return 0;
        }
    }
    return 1;
}
