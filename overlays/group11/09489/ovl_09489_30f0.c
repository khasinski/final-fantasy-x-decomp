#include "ultima_fury_blast.h"
#include "ovl_resident.h"

extern struct Oef2Hdr *D_01B00708;
extern EgoIVec D_01B008A0;      /* default rotation */
extern EgoStdMat D_01B008D0;    /* world */
extern EgoTaskTag D_01B00AE0;
extern EgoNode D_01B00AF8;      /* parent of the transforms */
extern EgoNode D_01B00B18;      /* parent of the drawn objects */
extern struct HeapMgr D_01B0EA60;
extern EgoPartRes *D_01B0EA8C;

extern void ultima_fury_blast_task(EgoTaskCall *);

void ultima_fury_blast_start(UltimaFuryBlast *blast, void *targets, EgoFloat4 *center, int exact, float size)
{
    ego_task_init(&blast->task, ultima_fury_blast_task, blast);
    ego_task_push_back(&D_01B00AE0, &blast->task);

    ego_vec_init(&blast->position, &D_01B00AF8);
    sceVu0CopyVector(&blast->position.v, center);

    ego_vec_init(&blast->scale, &D_01B00AF8);
    blast->scale.v.z = blast->scale.v.y = blast->scale.v.x = 1.0f;
    blast->scale.v.w = size * 0.56f;

    ego_std_mat_init(&blast->transform, &D_01B00AF8, &D_01B008D0, &blast->position, &D_01B008A0, &blast->scale);
    ego_part_init(&blast->part, &D_01B00B18, &blast->transform, D_01B0EA8C, &D_01B0EA60, 0);

    ego_se_init(&blast->se, &D_01B00AF8, &D_01B008D0, &blast->position, D_01B00708, 2);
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
