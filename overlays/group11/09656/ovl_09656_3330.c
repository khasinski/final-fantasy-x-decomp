#include "model_particle_scene.h"

#include "ovl_resident.h"
extern ParticleScene9607 *D_01B0A988;
extern float D_01B00984[3];
extern float D_01B009A0[3];

void *effect_camera_get_slot(int a0);

void dark_hellfire_ground_cam_local(float *out)
{
    float m[4][4];
    ParticleScene9607 *scene = D_01B0A988;

    sceVu0InversMatrix(m, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, m, scene->ground);
}

void dark_hellfire_cam_target_y50(void)
{
    float v[4];

    dark_hellfire_ground_cam_local(v);
    D_01B00984[0] = v[0];
    D_01B00984[1] = -50.0f;
    D_01B00984[2] = v[2];
}

void dark_hellfire_cam_target_y10(void)
{
    float v[4];

    dark_hellfire_ground_cam_local(v);
    D_01B009A0[0] = v[0];
    D_01B009A0[1] = -10.0f;
    D_01B009A0[2] = v[2];
}
