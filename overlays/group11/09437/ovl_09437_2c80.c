#include "common.h"

extern int D_01B0A608;

int blitz_ace_is_kick_timed_miss(void)
{
    return D_01B0A608 == 0;
}
