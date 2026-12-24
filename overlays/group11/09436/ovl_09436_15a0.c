#include "vector_ops.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "scene.h"

extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_vault_motion_cmds[];

int effect_target_get_handle(int a0);
int op_et_weapon_afterimage(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
void effect_target_set_org_mtx(int a0, void *a1);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

void energy_rain_afterimage_start(void)
{
    EnergyRainWork *w = g_scene_work;

    w->afterimage = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void energy_rain_dash_start(void)
{
    EnergyRainWork *w = g_scene_work;
    P8PObj *dash = &w->particles[7];
    P8Vec *origin = &w->origin;
    P8Mtx *matrix;

    particle_mgr_start(&g_particle_mgr, dash, 7, 0, 0, 0, 0.15f);
    copy_vec(&w->particles[7].trans, origin);
    matrix = &w->casterMatrix;
    dash->rot.f[1] = w->yaw;
    dash->trans.f[1] -= 0.5f;
    w->casterRotation.f[0] = 0.0f;
    w->casterRotation.f[1] = w->yaw;
    w->casterRotation.f[2] = 0.0f;
    w->casterRotation.f[3] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, matrix, &w->casterRotation);
    copy_vec(&w->casterMatrix.r[3], origin);
    copy_vec(&w->casterPosition, origin);
    effect_target_set_org_mtx(-1, matrix);
}

void energy_rain_approach_step(EffectScript *vm)
{
    EnergyRainWork *w = g_scene_work;
    float t;
    float omt;

    if (w->approachFrames > 0) {
        w->approachFrames -= 1;
    }
    t = (float)w->approachFrames / (float)w->approachDuration;
    omt = 1.0f - t;
    w->casterPosition.f[0] = w->approachEnd.f[0] * omt + w->origin.f[0] * t;
    w->casterPosition.f[2] = w->approachEnd.f[2] * omt + w->origin.f[2] * t;
    if (w->approachFrames == 8) {
        effect_motion_seq_init(-1, &g_caster_motion_seq, g_vault_motion_cmds);
    }
    if (w->approachFrames <= 0) {
        vm->state = EFFECT_SCRIPT_RUNNING;
    }
}
