/* Effect 09194 (Energy Ray): task that drives the scene. The caster rises from the ground, charges at the beam origin
 * after 1.75 seconds and fires after 4.5 seconds. The beam sweeps along a line across the targets; up to ten hit
 * particles follow it (beam_damage.c), and from the sixth step on the damage is applied. The camera has its
 * own task in camera_task.c. 09647 is the short version. */
#include "shared/ego/task_and_control_init.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/aeon_attack_scene_globals.h"

#include "shared/particle/beam/energy_ray_scene.h"
#include "ffx/oef2.h"

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern u8 g_caster_pos_vec[];
extern u8 g_target_center[];
extern EgoVec g_caster_ground_pos;
extern EgoVec g_beam_origin;
extern EgoSe g_takeoff_se;
extern EgoSe g_beam_charge_se;
extern EgoSe g_beam_se;
extern struct HeapMgr g_particle_heap_mgr;

extern void MsEffectEndMotion(s32, s32);
extern void energy_ray_beam_start(EnergyRayBeam *, EgoStdMat *);
extern void EgoLookAng_init(void *);

static __inline__ void init_lookang(EgoLookAng *obj, EgoIVec *rot, void *target, EgoVec *origin) {
    struct { EgoLookAng *obj; EgoIVec *rot; void *target; EgoVec *origin; } m;
    m.obj = obj; m.rot = rot; m.target = target; m.origin = origin;
    EgoLookAng_init(&m);
}

void energy_ray_scene_task(EgoTaskCall *call)
{
    EnergyRayScene *scene = call->context;

    scene->time += 1.0f / 30.0f;
    switch (scene->state) {
    case 0:
        if (g_target_model_kind == 1) {
            if (g_target_model_id == 0x1071) {
                TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 1));
            } else {
                TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 2));
            }
        } else {
            TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
        }
        scene->time = 0.0f;
        scene->state = 1;
        /* fall through */
    case 1:
        if (scene->time < 0.6f) {
            break;
        }
        scene->state = 2;
        /* fall through */
    case 2:
        if (scene->time > 0.75f) {
            ego_vec_init(&scene->takeoffScale, (EgoNode *)D_01B00A78);
            scene->takeoffScale.v.x = 1.0f;
            scene->takeoffScale.v.y = 1.0f;
            scene->takeoffScale.v.z = 1.0f;
            scene->takeoffScale.v.w = 0.6f;
            ego_std_mat_init(&scene->takeoffTransform, (EgoNode *)D_01B00A78, (EgoStdMat *)D_01B00830, &g_caster_ground_pos, (EgoIVec *)g_root_rot, &scene->takeoffScale);
            ego_part_init(&scene->takeoffParticle, (EgoNode *)D_01B00AB8, &scene->takeoffTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 3);
            scene->state = 3;

            ego_se_init(&g_takeoff_se, (EgoNode *)D_01B00A78, &scene->takeoffTransform, (EgoVec *)g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_takeoff_se, 0);
        }
        /* fall through */
    case 3:
        sceVu0AddVector(g_caster_pos_vec, g_caster_pos_vec, &scene->velocity);
        scene->velocity.y += 0.120000005f;
        if (scene->velocity.y < 0.0f) {
            break;
        }
        scene->state = 4;
        scene->casterLook.rate[0] = 0.1f;
        /* fall through */
    case 4:
        if (scene->time < 1.75f) {
            break;
        }
        ego_ivec_init(&scene->chargeRotation, (EgoNode *)D_01B00A78);
        ego_vec_init(&scene->chargeScale, (EgoNode *)D_01B00A78);
        scene->chargeScale.v.x = 1.0f;
        scene->chargeScale.v.y = 1.0f;
        scene->chargeScale.v.z = 1.0f;
        scene->chargeScale.v.w = 0.13f;

        ego_std_mat_init(&scene->chargeTransform, (EgoNode *)D_01B00A78, (EgoStdMat *)D_01B00830, &g_beam_origin, &scene->chargeRotation, &scene->chargeScale);
        scene->chargeTransform.order = 1;
        ego_part_init(&scene->chargeParticle, (EgoNode *)D_01B00AB8, &scene->chargeTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 0);

        init_lookang(&scene->chargeLook, &scene->chargeRotation, g_target_center, &g_beam_origin);
        scene->chargeLook.rate[0] = 1.0f;
        scene->chargeLook.rate[1] = 1.0f;
        scene->chargeLook.rate[2] = 1.0f;

        ego_se_init(&g_beam_charge_se, (EgoNode *)D_01B00A78, &scene->chargeTransform, (EgoVec *)g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_beam_charge_se, 0);
        scene->state = 5;
        break;
    case 5:
        if (scene->time < 4.5f) {
            break;
        }
        energy_ray_beam_start(&scene->beam, &scene->chargeTransform);
        ego_se_init(&g_beam_se, (EgoNode *)D_01B00A78, &scene->chargeTransform, (EgoVec *)g_root_pos, g_effect_oef2, 2);
        ego_se_start(&g_beam_se, 0);
        scene->state += 1;
        break;
    case 6: {
        EgoChr *summoner;
        EgoChr *target;
        if (MsEffectCheckMotion(g_caster_id) == 0) {
            break;
        }
        MsEffectEndMotion(g_caster_id, 0);
        summoner = (EgoChr *)D_01B012E0;
        target = summoner + 1;
        ego_chr_detach(summoner);
        ego_chr_restore(summoner);
        ego_chr_detach(target);
        ego_chr_restore(target);
        ego_task_unlink(call->task);
        break;
    }
    }
}
