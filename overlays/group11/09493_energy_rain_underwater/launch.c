#include "common.h"
#include "shared/math/vector_ops.h"
#include "scene_resources.h"
#include "scene.h"

extern u8 g_launch_sound_cmds[];

extern void effect_target_set_org_mtx(int, void *);

void energy_rain_uw_launch_start(void)
{
    EnergyRainWork *w = g_scene_work;
    P8PObj *launch = &w->particles[8];

    particle_mgr_start(&g_particle_mgr, launch, 8, 0.15f, 0, 0, 0);
    copy_vec(&launch->trans, &w->origin);
    launch->rot.f[1] = w->yaw;
    launch->trans.f[1] -= 2.0f;
    effect_sound_seq_init(&w->sounds[0], g_effect_oef2_data, g_launch_sound_cmds);
    launch->attachment = &w->sounds[0];
    w->casterRotation[0] = 0.0f;
    w->casterRotation[1] = w->yaw;
    w->casterRotation[2] = 0.0f;
    w->casterRotation[3] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, w->casterRotation);
    copy_vec(&w->casterMatrix.r[3], &w->origin);
    copy_vec(&w->casterPosition, &w->origin);
    effect_target_set_org_mtx(-1, &w->casterMatrix);
}
