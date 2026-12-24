#include "p6_overlay.h"
#include "trail_effect.h"

#include "ovl_resident.h"
/* The beam with its two tasks (the object of scene_54a0.inc.c). */
typedef struct {
    u8 pad0000[0x400];
    EgoTask damageTask;         /* 0x0400 */
    EgoTask motionTask;         /* 0x0418 */
    TrailAttachment emitter;    /* 0x0430 end points of the beam in the last frames */
    TrailEffect laser;          /* 0x0540 */
    u8 pad0EA0[0x1AE0];
    EgoVec scale;               /* 0x2980 */
    EgoIVec rotation;           /* 0x29B0 */
    EgoStdMat transform;        /* 0x29E0 */
    int spin[3];                /* 0x2B30 added to `rotation` every frame */
    u8 pad2B3C[4];
    int state;                  /* 0x2B40 */
    u8 pad2B44[0x0C];
    float time;                 /* 0x2B50 since the beam has faded out */
} EnergyRayBeam;

typedef struct {
    EgoTask *task;
    EnergyRayBeam *beam;
} EnergyRayBeamCall;

extern int g_update_paused;
extern int g_target_model_kind;
extern u8 g_beam_sweep_vec[];
extern u8 g_beam_sweep_start[];
extern u8 g_beam_aim_pos_vec[];

extern void EgoNode_detach(void *);
extern void EgoLzr_free(void *);
extern void EgoListItm_unlink(void *);

void energy_ray_short_beam_motion_task(EnergyRayBeamCall *call)
{
    float v[4];
    void *detach_msg;
    void *m2;
    void *unlink_msg;
    EnergyRayBeam *beam;

    beam = call->beam;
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
            TrailEffect *laser = &beam->laser;
            detach_msg = laser;
            EgoNode_detach(&detach_msg);
            m2 = laser;
            EgoLzr_free(&m2);
            unlink_msg = &beam->motionTask;
            EgoListItm_unlink(&unlink_msg);
        }
        break;
    }
}
