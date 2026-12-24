#include "ego_init.h"
#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"

extern float g_burst_times_sec[];
extern int g_caster_id;
extern EgoIVec g_root_rot;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_ovl_mgr;

void fire_burst_task(EgoTaskCall *task) {
    FireBurstScene *eff = task->context;

    eff->elapsed += 1.0f / 30.0f;
    if (eff->elapsed >= g_burst_times_sec[eff->nextBurst]) {
        if (eff->nextBurst >= 2) {
            MsSetDamage(g_caster_id, -5, 0);
        }

        ego_vec_init(&eff->positions[eff->nextBurst], (EgoNode *)g_scene_root);
        sceVu0CopyVector(&eff->positions[eff->nextBurst].v, &eff->basePos.v);

        eff->positions[eff->nextBurst].v.x += (frnd() - 1.0f) * 8.0f - 4.0f;
        eff->positions[eff->nextBurst].v.y += 2.5f - (frnd() - 1.0f) * 7.0f;
        eff->positions[eff->nextBurst].v.z += (frnd() - 1.0f) * 8.0f - 4.0f;
        eff->positions[eff->nextBurst].v.w = 1.0f;

        ego_vec_init(&eff->scales[eff->nextBurst], (EgoNode *)g_scene_root);
        eff->scales[eff->nextBurst].v.x = 1.0f;
        eff->scales[eff->nextBurst].v.y = 1.0f;
        eff->scales[eff->nextBurst].v.z = 1.0f;
        eff->scales[eff->nextBurst].v.w = (frnd() - 1.0f) * 0.6f + 0.9f;

        ego_std_mat_init(
            &eff->transforms[eff->nextBurst], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat,
            &eff->positions[eff->nextBurst], &g_root_rot, &eff->scales[eff->nextBurst]
        );
        ego_part_init(
            &eff->particles[eff->nextBurst], (EgoNode *)g_effect_root, &eff->transforms[eff->nextBurst],
            g_particle_cfg, &g_ovl_mgr, 0
        );

        eff->nextBurst++;
        if (eff->nextBurst >= 4) {
            ego_task_unlink(task->task);
        }
    }
}
