#include "common.h"

extern int MsVoiceStandby(void);

int threaten_voice_ready_poll(void)
{
    return MsVoiceStandby() == 0;
}
