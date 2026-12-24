#include "ultima_fury_blast.h"
#include "ovl_resident.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void ultima_fury_blast_task(EgoTaskCall *);

void ultima_fury_blast_start(UltimaFuryBlast *blast, void *targets, EgoFloat4 *center, int exact, float size)
{
    ego_task_init(&blast->task, ultima_fury_blast_task, blast);
    ego_task_push_back(&g_task_tag, &blast->task);

    ego_vec_init(&blast->position, &g_scene_root);
    sceVu0CopyVector(&blast->position.v, center);

    ego_vec_init(&blast->scale, &g_scene_root);
    blast->scale.v.z = blast->scale.v.y = blast->scale.v.x = 1.0f;
    blast->scale.v.w = size * 0.56f;

    ego_std_mat_init(&blast->transform, &g_scene_root, &g_root_mat, &blast->position, &g_root_rot, &blast->scale);
    ego_part_init(&blast->part, &g_effect_root, &blast->transform, g_particle_cfg, &g_particle_heap_mgr, 0);

    ego_se_init(&blast->se, &g_scene_root, &g_root_mat, &blast->position, g_effect_oef2, 2);
    ego_se_start(&blast->se, 0);

    if (exact == 0) {
        blast->position.v.x += (frnd() - 0.99f) * 80.0f + -40.0f;
        blast->position.v.y += (frnd() - 0.99f) * 40.0f + -20.0f;
        blast->position.v.z += (frnd() - 0.99f) * 80.0f + -40.0f;
    }

    blast->size = size;
    blast->targets = targets;
    blast->w2D4 = 0;
    blast->timer = 0;
    blast->state = 0;
}
