#include "blade_work.h"
#include "shared/battle/resident_api.h"

extern EgoVec g_root_pos;           /* position 0 */
extern EgoStdMat g_root_mat;        /* world */
extern EgoTaskTag g_task_tag;   /* the tasks of the scene */
extern EgoNode g_scene_root;   /* parent of the positions, matrices and sounds */
extern struct Oef2Hdr *g_effect_oef2;   /* resources of the effect */

void draws_sword_aura_fp_start(AuraFpWork *work)
{
    ego_task_init(&work->task, draws_sword_aura_fp_task, work);
    ego_task_push_back(&g_task_tag, &work->task);
    pppFpIDon(50);
    ego_se_init(&work->se, &g_scene_root, &g_root_mat, &g_root_pos, g_effect_oef2, 1);
    work->se.flags |= 6;
    ego_se_start(&work->se, 0);
    work->state = 0;
}
