#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "vu0.h"
#include "scene.h"

extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_leap_off_motion_cmds[];
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_target_set_damage_motion(s32, s32);

void energy_rain_vault_step(EffectScript *script)
{
    EnergyRainWork *w = g_scene_work;
    float *position;

    if (w->vaultFrames > 0) {
        w->vaultFrames--;
    }
    position = w->casterPosition.f;
    VU0_ADD_XYZ_INPLACE(position, w->vaultStep.f);

    if (w->vaultFrames == 8) {
        effect_motion_seq_init(-1, &g_caster_motion_seq, g_leap_off_motion_cmds);
    }
    if (w->vaultFrames == 1) {
        ParticlePlacement *hit = (ParticlePlacement *)&w->particles[6];
        particle_mgr_start(&g_particle_mgr, hit, 6, 0.25f, 0, 0, 0);
        MMI_COPY_VEC_A3(hit->translation, w->vaultEnd.f);
        hit->rotation[1] = w->yaw;
        hit->offset[1] = -4.0f;
        hit->offset[2] = -6.0f;
        effect_target_set_damage_motion(w->target, 13);
    }
    if (w->vaultFrames <= 0) {
        MMI_COPY_VEC_A3(position, w->vaultEnd.f);
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
