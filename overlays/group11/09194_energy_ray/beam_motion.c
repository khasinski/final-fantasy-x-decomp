#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/particle/beam/energy_ray_scene.h"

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
    EnergyRayLongBeam *beam;

    beam = call->context;
    if (g_update_paused != 0) {
        return;
    }

    {
        int x = beam->rotation.v.x;
        int y = beam->rotation.v.y;
        int z = beam->rotation.v.z;
        int spinX = beam->spin[0];
        int spinY = beam->spin[1];
        int spinZ = beam->spin[2];
        x += spinX;
        beam->rotation.v.x = x;
        beam->rotation.v.y = y + spinY;
        beam->rotation.v.z = z + spinZ;
    }

    sceVu0ScaleVector(v, g_beam_sweep_vec, beam->emitter.elapsedSquared);
    v[3] = 0.0f;
    if (g_target_model_kind == 1) {
        sceVu0AddVector(g_beam_aim_pos_vec, g_beam_sweep_start, v);
    } else {
        sceVu0AddVector(g_beam_aim_pos_vec, g_beam_sweep_start, v);
    }

    switch (beam->state) {
    case 0:
        if (beam->emitter.elapsedSquared > 0.75f) {
            beam->laser.stripOpacity -= 0.15f;
        }
        if (beam->laser.stripOpacity < 0.0f) {
            beam->laser.stripOpacity = 0.0f;
            beam->state = 2;
            beam->emitter.recording = 0;
            beam->laser.stripOpacity = 0.0f;
            beam->time = 0.0f;
        }
        break;
    case 2:
        beam->time += 0.033333335f;
        if (beam->time >= 2.0f) {
            TrailEffect *s0 = &beam->laser;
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
