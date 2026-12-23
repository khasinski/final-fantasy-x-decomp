#include "total_annihilation.h"

extern void EgoThCst_get_flag_800(void *);

void total_annihilation_arc_task(EgoTaskCall *call)
{
    LaserArc *arc = call->context;
    struct { ParticleNode *path; int arrived; } query;
    EgoFloat4 color;

loop:
    switch (arc->state) {
    case 0:
        arc->state = 0x10;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 0x10:
        query.path = &arc->path;
        EgoThCst_get_flag_800(&query);
        if (query.arrived) {
            arc->state = 0x50;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x50:
        arc->state = 0x51;
        arc->timer = 10;
        /* fallthrough */
    case 0x51:
        if (arc->timer <= 0) {
            arc->state = 0x80;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x80:
        arc->timer = 8;
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 0.0f;
        ego_part_start_color_fade(&arc->part, &color, arc->timer);
        arc->state++;
        /* fallthrough */
    case 0x81:
        arc->path.f2C -= 0.125f;
        if (arc->timer <= 0) {
            arc->state = 0x1000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x1000:
        if (arc->part.flags & 4) {
            ego_th_cst_detach(&arc->path);
            ego_th_cst_free(&arc->path);
            ego_rt_pos2_detach(&arc->origin);
            ego_rt_pos2_free(&arc->origin);
            ego_std_mat_detach(&arc->mat);
            ego_std_mat_free(&arc->mat);
            ego_vec_detach(&arc->scale);
            ego_vec_free(&arc->scale);
            ego_ivec_detach(&arc->rotation);
            ego_ivec_free(&arc->rotation);
            ego_th_tgt_detach(&arc->end);
            ego_th_tgt_free(&arc->end);
            ego_task_unlink(call->task);
            ego_task_free(call->task);
            arc->state = 0x2000;
        }
        break;
    }
    arc->timer--;
}
