/* One function shared by containers 09194, 09647: the includer defines SHARED_FN and declares the globals. */
#include "ego_init.h"
#include "trail_effect.h"

enum { BEAM_HITS = 10 };

/* The energy ray with its two tasks: EnergyRayBeam of scene_54a0.inc.c and of 09194/energy_ray.h, up to the hit times. */
typedef struct {
    u8 pad0000[0x400];
    EgoTask damageTask;             /* 0x0400 */
    EgoTask motionTask;             /* 0x0418 */
    TrailAttachment emitter;        /* 0x0430 */
    TrailEffect laser;              /* 0x0540 */
    EgoVec hitScale[BEAM_HITS];     /* 0x0EA0 */
    EgoStdMat hitMats[BEAM_HITS];   /* 0x1080 */
    EgoNdPart hitParts[BEAM_HITS];  /* 0x1DA0 */
    EgoVec hitPos[BEAM_HITS];       /* 0x27A0 */
    EgoVec scale;                   /* 0x2980 */
    EgoIVec rotation;               /* 0x29B0 */
    EgoStdMat transform;            /* 0x29E0 */
#ifndef ENERGY_RAY_SHORT            /* defined by 09647 */
    u8 pad2B30[0x150];
#endif
    int spin[3];                    /* 0x2C80 (09647: 0x2B30, all that follows is 0x150 lower too) */
    int damageState;                /* 0x2C8C 1: the ray hits */
    int state;                      /* 0x2C90 */
    int hits;                       /* 0x2C94 */
    float damageTime;               /* 0x2C98 */
    float nextHitTime;              /* 0x2C9C */
} EnergyRayDamageBeam;

#if defined(__R5900__)
typedef char EnergyRayDamageBeamLayout[
    offsetof(EnergyRayDamageBeam, emitter.samples) == 0x460 && offsetof(EnergyRayDamageBeam, laser.gapOpacity) == 0xE78 &&
    offsetof(EnergyRayDamageBeam, hitScale) == 0xEA0 && offsetof(EnergyRayDamageBeam, hitPos) == 0x27A0 &&
#ifdef ENERGY_RAY_SHORT
    offsetof(EnergyRayDamageBeam, hits) == 0x2B44 ? 1 : -1];
#else
    offsetof(EnergyRayDamageBeam, hits) == 0x2C94 ? 1 : -1];
#endif
#endif

/* Every 0.1 s one hit: particles where the ray touched something, and the damage number after the fifth. */
void SHARED_FN(EgoTaskCall *call)
{
    EnergyRayDamageBeam *beam = call->context;

    if (g_update_paused != 0) {
        return;
    }
    if (beam->hits != 0) {
        beam->laser.gapOpacity -= 0.04f;
        if (beam->laser.gapOpacity < 0.0f) {
            beam->laser.gapOpacity = 0.0f;
        }
    }
    if (beam->damageState != 1) {
        return;
    }
    beam->damageTime += (1.0f / 30.0f);
    if (beam->damageTime >= beam->nextHitTime) {
        if (beam->hits >= 5) {
            MsSetDamage(g_caster_id, -5, 0);
        }
        if (beam->emitter.samples[beam->hits][3] > 0.0f) {
            ego_vec_init(&beam->hitPos[beam->hits], (EgoNode *)g_scene_root);
            sceVu0CopyVector(&beam->hitPos[beam->hits].v, beam->emitter.samples[beam->hits]);
            beam->hitPos[beam->hits].v.w = 1.0f;

            ego_vec_init(&beam->hitScale[beam->hits], (EgoNode *)g_scene_root);
            beam->hitScale[beam->hits].v.x = 1.0f;
            beam->hitScale[beam->hits].v.y = 1.0f;
            beam->hitScale[beam->hits].v.z = 1.0f;

            if (g_target_model_kind == 1) {
                beam->hitScale[beam->hits].v.w = (frnd() - 1.0f) * 0.4f + 0.2f;
                ego_std_mat_init(&beam->hitMats[beam->hits], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat,
                                 &beam->hitPos[beam->hits], (EgoIVec *)g_root_rot, &beam->hitScale[beam->hits]);
                ego_part_init(&beam->hitParts[beam->hits], (EgoNode *)g_effect_root, &beam->hitMats[beam->hits],
                              g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 4);
            } else {
                beam->hitPos[beam->hits].v.y -= 1.0f;
                beam->hitScale[beam->hits].v.w = (frnd() - 1.0f) * 0.2f + 0.1f;
                ego_std_mat_init(&beam->hitMats[beam->hits], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat,
                                 &beam->hitPos[beam->hits], (EgoIVec *)g_root_rot, &beam->hitScale[beam->hits]);
                ego_part_init(&beam->hitParts[beam->hits], (EgoNode *)g_effect_root, &beam->hitMats[beam->hits],
                              g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 1);
            }
        }

        if (beam->hits == 0) {
            ego_se_init((EgoSe *)g_hit_ses, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, (EgoVec *)g_target_center,
                        g_effect_oef2, 3);
            ego_se_start((EgoSe *)g_hit_ses, 0);
            ego_se_init((EgoSe *)g_hit_ses + 1, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, (EgoVec *)g_target_center,
                        g_effect_oef2, 4);
            ego_se_start((EgoSe *)g_hit_ses + 1, 0);
        }

        beam->hits++;
        if (beam->hits >= BEAM_HITS) {
            ego_task_unlink(call->task);
        }
        beam->nextHitTime += 0.1f;
    }
}
