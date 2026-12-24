#include "common.h"

extern int g_limit_mode;

int blitz_ace_is_kick_timed_miss(void)
{
    return g_limit_mode == 0;
}
