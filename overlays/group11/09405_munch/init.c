/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B005F8..0x01B006CC (1 function).
 */
#include "shared/script/rcef/rcef_overlay.h"

int MsGetColorStatus(int id);
int MsGetDamageStatus(int effect, int id, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *);

extern W3Task *g_target_task;
extern int g_use_long_approach_dist;
extern int g_target_will_die;
extern int g_target_color_status;

extern void munch_ready_seq(W3Task *task);

void munch_init_seq(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];
    int caster = g_RcefMainCtx.caster;

    g_target_color_status = MsGetColorStatus(target);
    g_target_task = 0;
    g_use_long_approach_dist = (MsGetChrModelID(caster) == 0x1041);
    g_target_will_die = MsGetDamageStatus(g_RcefMainCtx.eff_id, target, 0, 0, 0, 0, 0, 0);
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(task, munch_ready_seq);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}
