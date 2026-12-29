#include "common.h"

extern void reaper_reset_calc_norm(void);

int reaper_end_reset_calc_norm(void)
{
    reaper_reset_calc_norm();
    return 1;
}
