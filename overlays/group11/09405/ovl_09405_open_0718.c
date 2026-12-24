/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B00718..0x01B00848 (1 function).
 */
#include "rcef_overlay.h"

extern int g_use_long_approach_dist;

extern void rcefSetMove(int chr_id, int a1, int a2, int a3, int t0, int t1, float f0, float f1, float f2, float f3, float f4);
extern void munch_swallow_motion_seq(W3Task *t);

void munch_approach_target_seq(W3Task *t)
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
    rcefTaskSetSeq(t, munch_swallow_motion_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMoveSeq);
    t->frame[t->sp].count = caster;
}
