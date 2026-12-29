/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B00718..0x01B00848 (1 function).
 */
#include "shared/script/rcef/rcef_overlay.h"

extern int g_use_long_approach_dist;

extern void rcefSetMove(int chr_id, int mode, int target, int frames, int d0, int d1, float speed, float offset, float scale, float z, float accel);
extern void munch_swallow_motion_seq(W3Task *task);

void munch_approach_target_seq(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;
    int target = g_RcefMainCtx.targets[0];
    float dist;

    rcefSetMotion(caster, 16);
    if (MsGetChrStatWeak(target) > 0) {
        dist = 4.0f;
    } else {
        dist = 0.0f;
    }
    switch (g_use_long_approach_dist) {
    case 0:
        rcefSetMove(caster, 2, 0, 30, 32, 32, 0.0f, dist + 5.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 1:
        rcefSetMove(caster, 2, 0, 30, 32, 32, 0.0f, dist + 9.0f, 0.0f, 0.0f, 0.0f);
        break;
    }
    rcefPlaySe(0);
    rcefTaskSetSeq(task, munch_swallow_motion_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMoveSeq);
    task->frame[task->sp].count = caster;
}
