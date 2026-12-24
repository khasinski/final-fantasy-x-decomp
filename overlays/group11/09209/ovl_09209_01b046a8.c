#include "common.h"
#include "ovl_vec.h"

extern Vec3 g_mid_camera_target_keys[2];

extern void diamond_dust_focus_to_cam_local(Vec3 *out);

void diamond_dust_set_cam_track_mid(void)
{
    Vec3 v;
    Vec3 *p;
    float x, y;

    diamond_dust_focus_to_cam_local(&v);
    p = g_mid_camera_target_keys;
    x = v.x - 0.3558f;
    y = v.y - 20.0f;
    p->x = x;
    p->y = y;
    p->z = v.z + 47.7333984375f;
    p++;
    p->x = x;
    p->y = y;
    p->z = v.z + 3.7334f;
}
