#include "common.h"

extern int MsVoiceStandby(void);

int ovl_09096_1390(void)
{
    return MsVoiceStandby() == 0;
}
