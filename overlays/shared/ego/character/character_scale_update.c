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

void EgoChrScl_visit(register EgoChrSclVisitArg *visit)
{
    EgoVec_visit(visit);
    if ((u8)(visit->flags & 1) == 0) {
        return;
    }
    MsGetChrScale(visit->p->chrId, &visit->p->base.v.x);
    visit->p->base.v.x = visit->p->base.v.x * visit->p->factor[0];
    visit->p->base.v.y = visit->p->base.v.y * visit->p->factor[1];
    visit->p->base.v.z = visit->p->base.v.z * visit->p->factor[2];
    visit->p->base.v.w = visit->p->factor[3];
}
