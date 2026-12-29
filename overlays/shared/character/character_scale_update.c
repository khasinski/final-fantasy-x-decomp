/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B078E0..0x01B079C0 (1 function, 224B).
 */
#include "common.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoChrScl *p;       /* 0x00 */
    u8 flags;           /* 0x04 */
} EgoChrSclVisitArg;

extern void EgoVec_visit(EgoChrSclVisitArg *arg);
extern void MsGetChrScale(s32 idx, float *v);

void EgoChrScl_visit(register EgoChrSclVisitArg *arg)
{
    EgoVec_visit(arg);
    if ((u8)(arg->flags & 1) == 0) {
        return;
    }
    MsGetChrScale(arg->p->chrId, &arg->p->base.v.x);
    arg->p->base.v.x = arg->p->base.v.x * arg->p->factor[0];
    arg->p->base.v.y = arg->p->base.v.y * arg->p->factor[1];
    arg->p->base.v.z = arg->p->base.v.z * arg->p->factor[2];
    arg->p->base.v.w = arg->p->factor[3];
}
