#include "scene.h"
#include "shared/ego/task_and_control_init.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;

void double_reaper_hit_burst_task(EgoTaskCall *call)
{
    DoubleReaperHitBurst *st = call->context;

    if (st->state == 0) {
        if (st->chr->flags & 0x400) {
            ego_vec_init(&st->pos, &g_scene_root);
            ego_chr_get_ground_pos(st->chr, &st->pos.v);
            ego_se_init(&st->se, &g_scene_root, &g_root_mat, &st->pos, g_effect_oef2, 1);
            st->se.volumeScale = st->se.volumeScale / st->targetCount;
            ego_se_start(&st->se, 0);
            ego_task_unlink(call->task);
        }
    }
    st->timer++;
}
