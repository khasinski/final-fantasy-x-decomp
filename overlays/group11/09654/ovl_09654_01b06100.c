#include "paired_scene.h"

#include "ovl_resident.h"
extern PairedScene *g_scene;

typedef struct {
    float x, y, z;
} Vec3_6158;

extern Vec3_6158 g_camera_target_keys[];

extern void *effect_camera_get_slot(int);

void zanmato_get_cam_local_target_pos(void *out_pos)
{
    u8 mat[0x40];
    PairedScene *scene = g_scene;

    sceVu0InversMatrix(mat, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out_pos, mat, &scene->targetPosition);
}

void zanmato_update_cam_target_pair(void)
{
    float target[4];
    Vec3_6158 *key;

    zanmato_get_cam_local_target_pos(target);
    key = g_camera_target_keys;
    key->x = target[0] + 5.9999f;
    key->y = target[1] - 15.0f;
    key->z = target[2] - 6.4552f;
    key++;
    key->x = target[0] + 5.9999f;
    key->y = target[1] - 40.0f;
    key->z = target[2] - 6.4552f;
}
