#include "shared/particle/model_particle_scene.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9649 *g_scene_work;
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void *effect_camera_get_slot(int);
extern void effect_targets_get_center_pos(void *);

void hellfire_restore_gray_fade(void)
{
    effect_screen_fade_gray_start(&g_scene_work->fade, 0.5f, 1.0f, 30, 0);
}

void hellfire_targets_center_cam_local(void *dst)
{
    float mtx[16];
    float vec[4];
    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    effect_targets_get_center_pos(vec);
    sceVu0ApplyMatrix(dst, mtx, vec);
}
