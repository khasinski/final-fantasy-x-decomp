/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B08580..0x01B085E8 (1 function, 104B).
 */
#include "common.h"
#include "shared/ego/effect_scheduler.h"

typedef struct {
    EgoIVec base;       /* 0x00 */
    s32 yawOffset;      /* 0x30 */
    u8 chrId;           /* 0x34 */
} EgoChrAngState;

typedef struct {
    EgoChrAngState *p;  /* 0x00 */
} EgoChrAngVisitArg;

extern void EgoIVec_visit(EgoChrAngVisitArg *arg);
extern s32 ego_chr_get_yaw16(s32 a);

void EgoChrAng_visit(register EgoChrAngVisitArg *visit)
{
    EgoIVec_visit(visit);
    visit->p->base.v.y = ego_chr_get_yaw16(visit->p->chrId) + visit->p->yawOffset;
}
