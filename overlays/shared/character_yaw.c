#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 132: battle character facing as an angle. Compiled with -O0. */

int MsGetChrDir(int id, float *out);
float ego_dir_rad_to_yaw(float rad);
int ego_rad_to_angle16(float rad);

int ego_chr_get_yaw16(register int id)
{
    float dir;

    MsGetChrDir(id, &dir);
    return ego_rad_to_angle16(ego_dir_rad_to_yaw(dir));
}
