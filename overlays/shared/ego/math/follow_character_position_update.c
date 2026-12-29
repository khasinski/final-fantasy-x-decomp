/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B07210..0x01B072E4 (1 function, 212B).
 */
#include "common.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoChrPos *p;       /* 0x00 */
    u8 flags;           /* 0x04 */
} EgoChrPosVisitArg;

extern void EgoVec_visit(EgoChrPosVisitArg *arg);
extern void MsGetChrCenterPos(s32 idx, float *v);

void EgoChrPos_visit(register EgoChrPosVisitArg *visit)
{
    EgoChrPos *d;

    EgoVec_visit(visit);
    if ((u8)(visit->flags & 1) == 0) {
        return;
    }
    d = visit->p;
    if ((u8)(d->flags & EGO_CHR_POS_CENTER) != 0) {
        MsGetChrCenterPos(d->chrId, &d->base.v.x);
    } else {
        MsGetChrPos(d->chrId, &d->base.v.x);
    }
    visit->p->base.v.w = 1.0f;
}
