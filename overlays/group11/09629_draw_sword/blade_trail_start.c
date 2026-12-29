#include "blade_work.h"
#include "shared/battle/resident_api.h"

extern EgoTaskTag g_task_tag;   /* the tasks of the scene */
extern struct Oef2Hdr *g_effect_oef2;   /* resources of the effect */

void draws_sword_blade_trail_start(TrailWork *trail, EgoChr *caster)
{
    EgoFloat4 mtx[4];
    EgoFloat4 offset;

    ego_task_init(&trail->task, draws_sword_blade_trail_task, trail);
    ego_task_push_back(&g_task_tag, &trail->task);
    ego_chr_get_bone_mtx(caster, 250, mtx);

    offset.x = 0.0f;
    offset.y = 10.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;
    sceVu0ApplyMatrix(&trail->previous, mtx, &offset);

    trail->animation = op_oef2_a_get(g_effect_oef2, 9, 0);
    trail->state = 0;
    trail->caster = caster;
}
