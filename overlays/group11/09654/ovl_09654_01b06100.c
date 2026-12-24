#include "common.h"

#include "ovl_resident.h"
extern u8 *g_scene;
typedef struct {
    float x, y, z;
} Vec3_6158;

extern Vec3_6158 g_camera_target_keys[];

extern void *effect_camera_get_slot(int);

void zanmato_get_cam_local_target_pos(void *a0)
{
    u8 mat[0x40];
    u8 *st = g_scene;

    sceVu0InversMatrix(mat, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(a0, mat, st + 0xCB0);
}

void zanmato_update_cam_target_pair(void)
{
    float v[4];
    Vec3_6158 *p;
    float x;
    float y;
    float z;
    float c1;
    float y1;
    float c4;
    float y2;

    zanmato_get_cam_local_target_pos(v);
    p = g_camera_target_keys;
    p->x = v[0] + 5.9999f;
    p->y = v[1] - 15.0f;
    p->z = v[2] - 6.4552f;
    p++;
    p->x = v[0] + 5.9999f;
    p->y = v[1] - 40.0f;
    p->z = v[2] - 6.4552f;
}
