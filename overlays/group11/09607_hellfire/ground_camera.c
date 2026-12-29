#include "shared/particle/model_particle_scene.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9607 *g_scene_work;

void *effect_camera_get_slot(int a0);

void dark_hellfire_ground_cam_local(float *out)
{
    float m[4][4];
    ParticleScene9607 *scene = g_scene_work;

    sceVu0InversMatrix(m, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, m, scene->ground);
}
