#include "common.h"
#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern Vec3 g_shatter_camera_pos_end;
extern Vec3 g_shatter_camera_target_end;


void diamond_dust_set_cam_shatter_view(void)
{
    Vec3 v;
    Vec3 *p;

    diamond_dust_focus_to_cam_local(&v);
    p = &g_shatter_camera_pos_end;
    p->x = v.x + 15.0f;
    p->y = v.y - 14.0f;
    p->z = v.z + 151.0f;
    if (MsGetBattleScene() == 0x01590000) {
        p->z = v.z + 130.0f;
    }
    p = &g_shatter_camera_target_end;
    p->x = v.x - 0.0f;
    p->y = v.y - 28.0f;
    p->z = v.z - 0.0f;
}
