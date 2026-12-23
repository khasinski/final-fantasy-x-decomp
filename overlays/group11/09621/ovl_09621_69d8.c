#include "jecht_shot.h"
#include "ovl_resident.h"

extern int op_oef2_tex_clut_cue_check(s32);

/* Task of the energy at the hand: it gathers, then bursts. */
void jecht_shot_impact_burst_task(EgoTaskCall *call)
{
    ImpactBurst *w = call->context;

again:
    switch (w->state) {
    case 0:
        w->timer = 0xB0;
        w->state++;
        /* fallthrough */
    case 1:
        if (w->timer <= 0) {
            w->state++;
        }
        break;
    case 2:
        w->scale.v.w *= 0.5f;
        if (w->scale.v.w <= 1.0f) {
            w->state = 10;
        }
        break;
    case 10:
        op_oef2_tex_clut_cue_multi(D_01B0070C, 11, 20, 2);
        w->state++;
        /* fallthrough */
    case 11:
        if (op_oef2_tex_clut_cue_check(2) == 0) {
            ego_vec_init(&w->burstScale, &D_01B00BB0);
            w->burstScale.v.x = 1.0f;
            w->burstScale.v.y = 1.0f;
            w->burstScale.v.z = 1.0f;
            w->burstScale.v.w = 15.75f;
            ego_std_mat_init(&w->burstFrame, &D_01B00BB0, w->frame.u120.p.parent, w->frame.n0, &D_01B00940,
                             &w->burstScale);
            ego_part_init(&w->burst, &D_01B00BF0, &w->burstFrame, D_01B17EB4, &D_01B17E88, 4);
            w->state++;
        }
        break;
    case 12:
        w->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000: {
        u32 finished = w->glow.flags & 4;

        if (finished & w->burst.flags) {
            ego_task_unlink(call->task);
            w->state = 20000;
        }
        break;
    }
    }
    w->timer--;
}
