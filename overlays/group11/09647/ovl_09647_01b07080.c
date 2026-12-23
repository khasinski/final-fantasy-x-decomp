#include "common.h"
#include "ovl_resident.h"

extern void *g_sym_0ff0;

int energy_ray_cleanup(void)
{
    Ch_EnClip(g_sym_0ff0, 1);
    return 0;
}
