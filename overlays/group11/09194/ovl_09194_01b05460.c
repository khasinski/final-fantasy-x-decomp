#include "common.h"

#include "ovl_resident.h"
#include "energy_ray.h"

extern int g_update_paused;
extern int g_target_model_kind;
extern u8 g_beam_sweep_vec[];
extern u8 g_beam_sweep_start[];
extern u8 g_beam_aim_pos_vec[];

extern void EgoNode_detach(void *);
extern void EgoLzr_free(void *);
extern void EgoListItm_unlink(void *);

void energy_ray_beam_motion_task(EgoTaskCall *call)
{
    float v[4];
    void *m1;
    void *m2;
    void *m3;
    EnergyRayBeam *beam;

    beam = call->context;
    if (g_update_paused != 0) {
        return;
    }

    {
        int t0 = beam->rotation.v.x;
        int v1 = beam->rotation.v.y;
        int v0 = beam->rotation.v.z;
        int a2 = beam->rotationStep[0];
        int a3 = beam->rotationStep[1];
        int t1 = beam->rotationStep[2];
        t0 += a2;
        beam->rotation.v.x = t0;
        beam->rotation.v.y = v1 + a3;
        beam->rotation.v.z = v0 + t1;
    }

    sceVu0ScaleVector(v, g_beam_sweep_vec, beam->emitter.elapsedSquared);
    v[3] = 0.0f;
    if (g_target_model_kind == 1) {
        sceVu0AddVector(g_beam_aim_pos_vec, g_beam_sweep_start, v);
    } else {
        sceVu0AddVector(g_beam_aim_pos_vec, g_beam_sweep_start, v);
    }

    switch (beam->motionState) {
    case 0:
        if (beam->emitter.elapsedSquared > 0.75f) {
            beam->strip.effect.stripOpacity -= 0.15f;
        }
        if (beam->strip.effect.stripOpacity < 0.0f) {
            beam->strip.effect.stripOpacity = 0.0f;
            beam->motionState = 2;
            beam->emitter.recording = 0;
            beam->strip.effect.stripOpacity = 0.0f;
            beam->fadeTime = 0.0f;
        }
        break;
    case 2:
        beam->fadeTime += 0.033333335f;
        if (beam->fadeTime >= 2.0f) {
            TrailEffect *s0 = &beam->strip.effect;
            m1 = s0;
            EgoNode_detach(&m1);
            m2 = s0;
            EgoLzr_free(&m2);
            m3 = &beam->motionTask;
            EgoListItm_unlink(&m3);
        }
        break;
    }
}
