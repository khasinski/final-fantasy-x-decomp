#include "shared/particle/model_particle_scene.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9607 *g_scene_work;
extern float g_slab_throw_camera_target_end[3];
extern float g_hit_camera_target[3];

void *effect_camera_get_slot(int index);

void dark_hellfire_ground_cam_local(float *out)
{
    float inverse[4][4];
    ParticleScene9607 *scene = g_scene_work;

    sceVu0InversMatrix(inverse, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, inverse, scene->ground);
}

void dark_hellfire_cam_target_y50(void)
{
    float local[4];

    dark_hellfire_ground_cam_local(local);
    g_slab_throw_camera_target_end[0] = local[0];
    g_slab_throw_camera_target_end[1] = -50.0f;
    g_slab_throw_camera_target_end[2] = local[2];
}

void dark_hellfire_cam_target_y10(void)
{
    float local[4];

    dark_hellfire_ground_cam_local(local);
    g_hit_camera_target[0] = local[0];
    g_hit_camera_target[1] = -10.0f;
    g_hit_camera_target[2] = local[2];
}
