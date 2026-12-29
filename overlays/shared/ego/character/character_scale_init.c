/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B07838..0x01B078B8 (1 function, 128B).
 */
#include "common.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoChrScl *p;       /* 0x00 */
} EgoChrSclInitArg;

extern void EgoNode_attach(EgoChrSclInitArg *arg);

void EgoChrScl_init_base(register EgoChrSclInitArg *arg)
{
    EgoNode_attach(arg);
    arg->p->factor[0] = 1.0f;
    arg->p->factor[1] = 1.0f;
    arg->p->factor[2] = 1.0f;
    arg->p->factor[3] = 1.0f;
}
