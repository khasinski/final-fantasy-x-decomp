/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B005F8..0x01B006CC (1 function).
 */
#include "rcef_overlay.h"

int MsGetColorStatus(int id);
int MsGetDamageStatus(int effect, int id, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *);

extern int D_01B01CD0;
extern int D_01B01D14;
extern int D_01B01D18;
extern int D_01B01D1C;

extern void munch_ready_seq(W3Task *t);

void munch_init_seq(W3Task *t)
{
    int target = D_00313CB0.targets[0];
    int caster = D_00313CB0.caster;

    D_01B01D1C = MsGetColorStatus(target);
    D_01B01CD0 = 0;
    D_01B01D14 = (MsGetChrModelID(caster) == 0x1041);
    D_01B01D18 = MsGetDamageStatus(D_00313CB0.eff_id, target, 0, 0, 0, 0, 0, 0);
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, munch_ready_seq);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}
