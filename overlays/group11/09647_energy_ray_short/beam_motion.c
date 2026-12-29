#include "beam_work.h"
#include "shared/battle/resident_api.h"

extern int g_update_paused;
extern int g_target_model_kind;
extern u8 g_beam_sweep_vec[];
extern u8 g_beam_sweep_start[];
extern u8 g_beam_aim_pos_vec[];

void energy_ray_short_beam_motion_task(EgoTaskCall *call)
{
    float v[4];
    EnergyRayShortBeam *beam = call->context;

    if (g_update_paused != 0) {
        return;
    }

    beam->rotation.v.x += beam->spin[0];
    beam->rotation.v.y += beam->spin[1];
    beam->rotation.v.z += beam->spin[2];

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
            ego_node_detach(&beam->laser.node);
            ego_lzr_free(&beam->laser);
            ego_task_unlink(&beam->motionTask);
        }
        break;
    }
}
