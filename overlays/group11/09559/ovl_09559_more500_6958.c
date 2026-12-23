#include "common.h"

extern int D_01B1DBA0, D_01B1DBA4, D_01B1DBA8;

void scene_camera_seq_stop(void)
{
    D_01B1DBA0 = 0;
}
