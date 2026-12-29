/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B084E0..0x01B08540 (1 function, 96B).
 */
#include "common.h"
#include "shared/ego/effect_scheduler.h"

typedef struct {
    EgoIVec base;       /* 0x00 */
    s32 yawOffset;      /* 0x30 */
} EgoChrAngState;

typedef struct {
    EgoChrAngState *p;  /* 0x00 */
} EgoChrAngInitArg;

extern void EgoIVec_init_base(EgoChrAngInitArg *arg);

void EgoChrAng_init_base(register EgoChrAngInitArg *arg)
{
    EgoIVec_init_base(arg);
    arg->p->yawOffset = 0;
    arg->p->base.v.x = arg->p->base.v.y = arg->p->base.v.z = 0;
}
